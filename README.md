# Seed

An x86-64 bare-metal OS workshop. GNU Make builds with a Windows-hosted freestanding Clang/LLD toolchain, and Windows QEMU boots the image. Limine provides the bootloader for both legacy BIOS and x86-64 UEFI.

- `kernel/` holds your kernel sources and linker script. Make discovers nested C, GNU assembly, and NASM files in `kernel/`, `drivers/`, `boot/`, `graphics/`, and `lib/`. Add more roots to `SOURCE_DIRS` in `config.mk`. Make searches the project root, the top-level `include/` directory, each source root, and each source root's `include/` subdirectory for headers by default. Set `INCLUDE_DIRS` to customize the header search.
- `third_party/` caches the pinned Limine binary release. The first build downloads it and verifies its SHA-256 digest.
- `iso/` holds generated images, objects, symbols, and logs. Debug output goes under `iso/debug/`, and release output under `iso/release/`.

## Build and run

In the **MSYS2 UCRT64** terminal, run the following from the project root. In PowerShell, use `.\make.ps1 iso` and `.\make.ps1 run`.

```sh
make iso
make run
```

The ISO is `iso/debug/seed.iso`. Until the linker script exists, Make compiles any kernel sources and packages a Limine menu ISO. The Seed entry needs a linked kernel. Use `make compile` to check sources independently. Add your own Limine-compatible kernel sources and `kernel/kernel.ld` to package an ELF at `/boot/kernel.elf`. The Seed menu entry lives in `limine.conf`.

QEMU uses legacy BIOS by default. Set `QEMU_FIRMWARE` and `QEMU_FIRMWARE_VARS` as shown in the environment guide to test UEFI. QEMU connects COM1 to the CLion Run console or the terminal by default. Set `QEMU_DISPLAY=none` for a headless run. For debugging, use `make debug` and `make gdb` in separate terminals. Use `make disasm`, `make symbols`, and `make inspect` once the kernel ELF exists.

See [Environment setup](ENVIRONMENT.md) for Windows packages and CLion settings. [Limine release](https://github.com/Limine-Bootloader/Limine/releases/tag/v12.11.3)

## QEMU monitor

In the QEMU window, press **Ctrl+Alt+2** for the monitor and **Ctrl+Alt+1** to return to the guest display. After selecting **Seed** in Limine, run `info registers` to inspect the CPU registers, including RIP. Use `info status` to see whether the VM is running and `x/6i $rip` to disassemble at the current instruction pointer. Use `stop` and `cont` to pause and resume the guest.

For a headless monitor in PowerShell, run `.\make.ps1 run QEMU_DISPLAY=none QEMU_MONITOR=stdio QEMU_SERIAL=none`. To keep serial output while using the terminal monitor, set `QEMU_SERIAL=file:iso/debug/serial.log`.