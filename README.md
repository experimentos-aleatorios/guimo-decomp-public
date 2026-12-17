# Guimo Decompilation

Byte-matching decompilation of the 1997 MS-DOS game **Guimo** (`guimo.exe`, DJGPP 2.01 / GCC 2.7.2.1 COFF executable).

This repository contains **source code and build files only**. No game assets, data files, or copyrighted executables are included.

## Target Binary

- **Executable:** `guimo.exe` (MS-DOS DJGPP v2.01 / go32-v2)
- **Size:** `549,888` bytes
- **SHA-256:** `9c0e5b96d9d36c89ef2da5f444502ff232399987052f428ce172c98bef40889a`

## Repository Layout

- `src/` — Reconstructed C/C++ game sources, CRT0/runtime startup files, and linker script (`src/link/djgpp.djl`).
- `include/` — Shared header (`include/guimo_decomp.h`).
- `build/` — Minimal build driver, toolchain fetcher, COFF slice/link helper, and section placement tables.
- `Makefile` — Top-level build targets.

## Prerequisites (Linux)

- `python3`, `bash`, `curl`, `unzip`, `tar`, `make`, `binutils` (`ar`)
- `dosbox-x` (used to run the DJGPP 2.01 `ld` / `stubify` link step)
- 32-bit C compiler (`gcc-multilib` on x86_64 Linux) to build native GCC 2.7.2.1 (`cc1`/`cc1plus`) and GNU `as` 2.7 from upstream sources

## Building

1. **Fetch the upstream DJGPP 2.01 / GCC 2.7.2.1 / binutils 2.7 packages:**

   ```sh
   make toolchain
   ```

2. **Build the native Linux GCC 2.7.2.1 (`cc1`, `cc1plus`) and GNU `as` 2.7:**

   ```sh
   make native-cc
   ```

3. **Build `GUIMO.EXE`:**

   ```sh
   make
   ```

   If you already have the toolchain in another directory, pass `TC=/path/to/toolchain`:

   ```sh
   TC=/path/to/toolchain make
   ```

   To assemble with DOS `as.exe` inside DOSBox-X instead of host `gas 2.7`, pass `NATIVE_AS=0`.

   To also compare the built executable directly against your own legally owned copy of `guimo.exe`:

   ```sh
   VERIFY=/path/to/guimo.exe make
   ```

The output executable is written to `build/out/GUIMO.EXE` and checked against the expected SHA-256 hash automatically.

## Third-Party Licensing Note

Startup code under `src/crt0/` and DJGPP runtime library members extracted at build time come from DJGPP 2.01 (`djdev201` / `djlsr201`, Copyright DJ Delorie, see `COPYING.DJ` in the DJGPP distribution).
