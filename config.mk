MODE ?= debug
PREVIEW ?= 0
TARGET ?= x86_64-unknown-none-elf
CLANG ?= clang
LINKER ?= ld.lld
NASM ?= nasm
NDISASM ?= ndisasm
GDB ?= gdb
QEMU ?= qemu-system-x86_64
READELF ?= x86_64-elf-readelf
NM ?= x86_64-elf-nm
GNU_AS ?= x86_64-elf-as
OBJDUMP ?= x86_64-elf-objdump

LIMINE_VERSION := 12.11.3
LIMINE_URL := https://github.com/Limine-Bootloader/Limine/releases/download/v$(LIMINE_VERSION)/limine-binary.tar.gz
LIMINE_SHA256 := 1bd3116e73f58024abd4b288e6045aa5b2b74a3be5326820c7b06a0a9a6d30e6
LIMINE_ARCHIVE := third_party/limine-$(LIMINE_VERSION).tar.gz
LINKER_SCRIPT ?= kernel/kernel.ld
SOURCE_DIRS ?= kernel drivers boot graphics lib
INCLUDE_DIRS ?= . include $(SOURCE_DIRS) $(addsuffix /include,$(SOURCE_DIRS))
CPPFLAGS_TARGET ?=
CFLAGS_TARGET ?= -std=c17 -Wall -Wextra -ffreestanding -fno-stack-protector -fno-pic -fno-pie -mcmodel=kernel -mno-red-zone -mno-mmx -mno-sse -mno-sse2
ASFLAGS_TARGET ?= -fno-pic -fno-pie
NASMFLAGS_TARGET ?=
LDFLAGS_TARGET ?= -m elf_x86_64 --no-dynamic-linker --build-id=none -z max-page-size=0x1000
CFLAGS_debug ?= -Og -g
CFLAGS_release ?= -O2
ASFLAGS_debug ?= -g
NASMFLAGS_debug ?= -g -F dwarf

QEMU_FIRMWARE ?=
QEMU_FIRMWARE_VARS ?=
QEMU_MACHINE ?= pc
QEMU_MEMORY ?= 128M
QEMU_CPUS ?= 1
QEMU_DISPLAY ?=
QEMU_SERIAL ?= stdio
QEMU_MONITOR ?= $(if $(filter mon:%,$(QEMU_SERIAL)),,$(if $(filter none,$(QEMU_DISPLAY)),none,vc))
QEMU_LOG ?=
GDB_PORT ?= 1234
