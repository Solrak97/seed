.DEFAULT_GOAL := all
.DELETE_ON_ERROR:

include config.mk

ifeq ($(filter $(MODE),debug release),)
$(error Set MODE to debug or release)
endif

OUT := iso/$(MODE)
KERNEL := $(OUT)/kernel.elf
ISO := $(OUT)/seed.iso
SOURCE_ROOTS := $(wildcard $(SOURCE_DIRS))
SOURCES := $(if $(SOURCE_ROOTS),$(shell find $(SOURCE_ROOTS) -type f \( -name '*.c' -o -name '*.s' -o -name '*.S' -o -name '*.asm' \) | LC_ALL=C sort))
INCLUDE_FLAGS := $(addprefix -I,$(INCLUDE_DIRS))
NASM_INCLUDE_FLAGS := $(addprefix -I,$(addsuffix /,$(patsubst %/,%,$(INCLUDE_DIRS))))
OBJECTS := $(addprefix $(OUT)/obj/,$(addsuffix .o,$(SOURCES)))
CONFIG_DEPS := Makefile config.mk
ISO_OBJECTS := $(if $(filter-out 1,$(PREVIEW)),$(OBJECTS))
KERNEL_INPUT := $(if $(and $(ISO_OBJECTS),$(wildcard $(LINKER_SCRIPT))),$(KERNEL))
QEMU_FLASH_CODE = -drive "if=pflash,unit=0,format=raw,readonly=on,file=$(QEMU_FIRMWARE)"
QEMU_FLASH_VARS = -drive "if=pflash,unit=1,format=raw,snapshot=on,file=$(QEMU_FIRMWARE_VARS)"
QEMU_ARGS = -machine "$(QEMU_MACHINE)" -m "$(QEMU_MEMORY)" -smp "$(QEMU_CPUS)" \
	-cdrom "$(ISO)" -boot order=d -serial "$(QEMU_SERIAL)" \
	$(if $(QEMU_FIRMWARE),$(QEMU_FLASH_CODE)) \
	$(if $(QEMU_FIRMWARE_VARS),$(QEMU_FLASH_VARS)) \
	$(if $(QEMU_DISPLAY),-display $(QEMU_DISPLAY)) $(if $(QEMU_MONITOR),-monitor "$(QEMU_MONITOR)") \
	$(if $(QEMU_LOG),-d $(QEMU_LOG) -D "$(OUT)/qemu.log")

.PHONY: all iso compile kernel image run debug gdb disasm symbols inspect clean check help FORCE
all: iso
iso image: $(ISO)
	@printf 'ISO: %s\n' "$$(cygpath -aw "$(ISO)")"
compile: $(OBJECTS)
kernel: $(KERNEL)

$(LIMINE_ARCHIVE):
	@mkdir -p "$(@D)"
	curl -fLsS --retry 2 -o "$@.download" "$(LIMINE_URL)"
	@printf '%s  %s\n' '$(LIMINE_SHA256)' '$@.download' | sha256sum -c -
	mv -fT -- "$@.download" "$@"

# Update the inventory only when sources are added or removed.
$(OUT)/inputs: FORCE
	@mkdir -p "$(@D)"
	@printf '%s\n' '$(OBJECTS)' '$(LINKER_SCRIPT)' '$(KERNEL_INPUT)' > "$@.tmp"
	@if cmp -s "$@.tmp" "$@"; then rm -f "$@.tmp"; else mv -f "$@.tmp" "$@"; fi

$(ISO): $(ISO_OBJECTS) $(KERNEL_INPUT) $(OUT)/inputs $(LIMINE_ARCHIVE) limine.conf build-iso.sh $(CONFIG_DEPS)
	sh build-iso.sh "$(LIMINE_ARCHIVE)" "$(LIMINE_SHA256)" limine.conf "$@" $(if $(KERNEL_INPUT),"$(KERNEL_INPUT)")

ifeq ($(and $(OBJECTS),$(wildcard $(LINKER_SCRIPT))),)
$(KERNEL): FORCE
	@printf '%s\n' 'Cannot link the kernel. Add source under $(SOURCE_DIRS) and provide $(LINKER_SCRIPT). Use make compile to check sources or make iso to build the Limine menu.' >&2
	@exit 1
else
$(KERNEL): $(OBJECTS) $(LINKER_SCRIPT) $(OUT)/inputs $(CONFIG_DEPS)
	$(LINKER) $(LDFLAGS_TARGET) -T "$(LINKER_SCRIPT)" -o "$@" $(OBJECTS)
endif

$(OUT)/obj/%.c.o: %.c $(CONFIG_DEPS)
	@mkdir -p "$(@D)"
	$(CLANG) --target=$(TARGET) $(CPPFLAGS_TARGET) $(INCLUDE_FLAGS) $(CFLAGS_TARGET) $(CFLAGS_$(MODE)) -MMD -MP -MF "$(@:.o=.d)" -c "$<" -o "$@"

$(OUT)/obj/%.S.o: %.S $(CONFIG_DEPS)
	@mkdir -p "$(@D)"
	$(CLANG) --target=$(TARGET) $(CPPFLAGS_TARGET) $(INCLUDE_FLAGS) $(ASFLAGS_TARGET) $(ASFLAGS_$(MODE)) -MMD -MP -MF "$(@:.o=.d)" -c "$<" -o "$@"

$(OUT)/obj/%.s.o: %.s $(CONFIG_DEPS)
	@mkdir -p "$(@D)"
	$(GNU_AS) --64 $(INCLUDE_FLAGS) $(ASFLAGS_$(MODE)) --MD "$(@:.o=.d)" -o "$@" "$<"

$(OUT)/obj/%.asm.o: %.asm $(CONFIG_DEPS)
	@mkdir -p "$(@D)"
	$(NASM) -f elf64 $(NASMFLAGS_TARGET) $(NASM_INCLUDE_FLAGS) $(NASMFLAGS_$(MODE)) -MD "$(@:.o=.d)" -o "$@" "$<"

run debug: iso
	$(QEMU) $(QEMU_ARGS) $(if $(filter debug,$@),-no-reboot -no-shutdown -S -gdb tcp:127.0.0.1:$(GDB_PORT))

gdb:
	$(GDB) $(if $(and $(KERNEL_INPUT),$(wildcard $(KERNEL))),"$(KERNEL)") -ex "target remote 127.0.0.1:$(GDB_PORT)"

disasm: kernel
	$(OBJDUMP) -d "$(KERNEL)"

symbols: kernel
	$(NM) -n "$(KERNEL)"

inspect: kernel
	$(READELF) -h -S -l "$(KERNEL)"

clean:
	rm -rf -- iso/debug iso/release

check:
	sh check.sh "$(CLANG)" "$(LINKER)" "$(READELF)" "$(TARGET)" "$(NASM)" "$(NDISASM)" "$(GDB)" "$(QEMU)" "$(NM)" "$(GNU_AS)" "$(OBJDUMP)"

help:
	@printf '%s\n' 'all      Build the Limine ISO' 'iso      Build the BIOS and UEFI ISO' \
		'image    Alias for iso' 'compile  Compile kernel sources without linking' 'kernel   Build the freestanding kernel ELF' \
		'run      Boot the ISO in QEMU' 'debug    Start paused QEMU with a localhost GDB server' \
		'gdb      Attach to QEMU' 'disasm   Disassemble the kernel ELF' \
		'symbols  List ELF symbols' 'inspect  Display ELF headers and sections' \
		'clean    Remove debug and release builds' 'check    Verify tools and target' 'help     List targets'

FORCE:

-include $(OBJECTS:.o=.d)
