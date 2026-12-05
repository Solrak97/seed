# Windows development environment

Seed lives on the Windows filesystem. MSYS2 UCRT64 provides GNU Make and shell utilities and launches Windows builds of Clang, LLD, NASM, GDB, and QEMU. The target is x86-64 bare metal and the future kernel is freestanding ELF. Limine supports BIOS and x86-64 UEFI.

## Install the tools

Install [MSYS2](https://www.msys2.org/) in `C:\msys64` or use `winget install --id MSYS2.MSYS2 --exact` in PowerShell. Open **MSYS2 UCRT64** and run the full upgrade. If it asks you to close the terminal, reopen UCRT64 and repeat the upgrade.

```sh
pacman -Syu
```

In UCRT64, install the packages.

```sh
pacman -S --needed make git diffutils xorriso dosfstools \
    mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-clang \
    mingw-w64-ucrt-x86_64-lld mingw-w64-ucrt-x86_64-x86_64-elf-binutils \
    mingw-w64-ucrt-x86_64-nasm mingw-w64-ucrt-x86_64-gdb \
    mingw-w64-ucrt-x86_64-qemu mingw-w64-ucrt-x86_64-mtools
```

QEMU also ships EDK II firmware, including `C:\msys64\ucrt64\share\qemu\edk2-x86_64-code.fd` for future UEFI work. QEMU defaults to the PC BIOS. To test UEFI from UCRT64, run `make run QEMU_FIRMWARE=C:/msys64/ucrt64/share/qemu/edk2-x86_64-code.fd QEMU_FIRMWARE_VARS=C:/msys64/ucrt64/share/qemu/edk2-i386-vars.fd`.

Open the checkout in UCRT64, for example `cd /c/Users/luisc/dev/seed`. To record versions and verify the target, run the following.

```sh
mkdir -p iso
make check > iso/tool-versions.log 2>&1
cat iso/tool-versions.log
```

Check the Make exit status before treating the report as complete. The check compiles a temporary probe and verifies x86-64 ELF64 output with no dynamic interpreter or shared-library dependency. In PowerShell you can also run `.\make.ps1 check` or pass any other Make target or variable assignment. Set `SEED_MSYS2_ROOT` in PowerShell if MSYS2 has a custom install location.

## Build assumptions

Clang targets `x86_64-unknown-none-elf` and LLD invokes the x86-64 ELF linker directly. Raw GNU assembly (`.s`) uses `x86_64-elf-as`. Use `#include` in preprocessed GNU assembly (`.S`) for dependency tracking. The kernel flags disable the red zone, position-independent code, stack protector, and C compiler use of MMX/SSE. A freestanding compiler can still emit calls for operations such as memory copies. The target must supply any required routines. The hybrid Limine ISO includes both BIOS and UEFI boot entries. The Makefile adds the kernel ELF when kernel sources and a linker script are present.

## CLion on Windows

1. Open **Settings → Build, Execution, Deployment → Toolchains**. Add a **MinGW** toolchain. Set the toolset to `C:\msys64\ucrt64`, the C compiler to `ucrt64\bin\clang.exe`, the C++ compiler to `ucrt64\bin\clang++.exe`, and the debugger to `ucrt64\bin\gdb.exe` under the MSYS2 root. Ensure both `C:\msys64\ucrt64\bin` and `C:\msys64\usr\bin` are on the toolchain environment PATH, in that order. An IDE started from an environment with those PATH entries also inherits them.
2. Set GNU Make to `C:\msys64\usr\bin\make.exe` in **Settings → Build, Execution, Deployment → Build Tools → Make**. Open the root `Makefile` as a project and select the toolchain in the Makefile settings. After adding source, use **Tools → Makefile → Clean and Reload Makefile Project**. For NASM highlighting, associate `*.asm` with Assembly or use a syntax-only NASM plugin.
3. Use **Seed - Build ISO**, **Seed - Boot in QEMU**, or **Seed - Start QEMU Paused** from the CLion run dropdown. These shared configurations call the Windows Make launcher. Use **Seed - Boot Limine Preview** to open the Limine menu before the kernel and linker script are ready.
4. Start `make debug`. Once an ELF with symbols exists, add a **Remote Debug** configuration, select GDB, enter `127.0.0.1:1234`, and select `iso/debug/kernel.elf` as the symbol file. For register or memory inspection, use `make gdb` and run `info registers` or `monitor xp /16bx 0x7c00`.
5. In **Settings → Plugins → Installed**, disable any installed AI Assistant, Junie, and other generative coding plugins. In **Settings → Editor → General → Inline Completion**, disable any generative or full-line providers still enabled. Keep standard completion and inspections enabled.

[CLion Windows toolchains](https://www.jetbrains.com/help/clion/quick-tutorial-on-configuring-clion-on-windows.html) · [Makefile projects](https://www.jetbrains.com/help/clion/makefiles-support.html) · [Remote debugging](https://www.jetbrains.com/help/clion/remote-debug.html)
