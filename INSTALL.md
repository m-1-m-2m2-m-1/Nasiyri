# Installing Nasiyri

One responsibility: get `nasiyri` running on your machine. For usage, see
[MANUAL.md](MANUAL.md).

- [Requirements](#1-requirements)
- [Ubuntu / Debian](#2-ubuntu--debian)
- [Fedora](#3-fedora)
- [Arch Linux](#4-arch-linux)
- [macOS](#5-macos)
- [Windows](#6-windows)
- [Build options](#7-build-options)
- [Verification](#8-verification)
- [Troubleshooting](#9-troubleshooting)
- [Uninstall](#10-uninstall)
- [Docker](#11-docker)

---

## 1. Requirements

### Runtime (required)

| Component | Version | Notes |
| :--- | :--- | :--- |
| GTK+ 3 | ≥ 3.22 | GUI |
| GLib | ≥ 2.56 | Core, `GModule` |
| Arabic font | — | Noto Naskh Arabic (recommended), Amiri, Scheherazade New, or Traditional Arabic |

### Build (required)

| Component | Version |
| :--- | :--- |
| GCC or Clang | C11 |
| make | any |
| pkg-config | any |

### Optional (auto-detected at build time)

| Component | Purpose | `pkg-config` name | Package (Debian) |
| :--- | :--- | :--- | :--- |
| Hunspell | morphology, spell check | `hunspell` | `libhunspell-dev` |
| libzim | Zim dictionary reader | `libzim` | `libzim-dev` |
| gfxprim / libstardict | StarDict reader | — (header check) | build from source |
| LibreOffice | ODT read/write | — (`soffice` in PATH) | `libreoffice-writer` |
| zlib | MDict decompression | `zlib` | `zlib1g-dev` |
| liblzma | MDict LZMA | `liblzma` | `liblzma-dev` |
| libsodium | MDict encryption | `libsodium` | `libsodium-dev` |

If an optional dependency is missing, the corresponding backend is disabled
and Nasiyri still builds and runs.

---

## 2. Ubuntu / Debian

### Minimal install

```bash
sudo apt update
sudo apt install build-essential pkg-config \
                 libgtk-3-dev libglib2.0-dev \
                 fonts-noto-core fonts-noto-arabic
```

### Full install (all backends)

```bash
sudo apt install build-essential pkg-config \
                 libgtk-3-dev libglib2.0-dev \
                 libhunspell-dev libzim-dev \
                 zlib1g-dev liblzma-dev libsodium-dev \
                 libreoffice-writer \
                 fonts-noto-core fonts-noto-arabic
```

### Build and run

```bash
git clone https://github.com/example/nasiyri.git
cd nasiyri
make
./nasiyri
```

### Install system-wide

```bash
sudo make install
# binary → /usr/local/bin/nasiyri
# docs   → /usr/local/share/doc/nasiyri/
```

---

## 3. Fedora

```bash
sudo dnf install gcc make pkg-config \
                 gtk3-devel glib2-devel \
                 hunspell-devel zimlib-devel \
                 zlib-devel xz-devel libsodium-devel \
                 libreoffice-writer \
                 google-noto-sans-arabic-fonts
make && ./nasiyri
```

---

## 4. Arch Linux

```bash
sudo pacman -S base-devel gtk3 glib2 hunspell zim \
               zlib xz libsodium libreoffice-fresh \
               noto-fonts noto-fonts-extra
make && ./nasiyri
```

---

## 5. macOS

```bash
brew install gtk+3 glib pkg-config hunspell zim-tools
make && ./nasiyri
```

If Homebrew's GTK is not found, set the prefix explicitly:

```bash
export PKG_CONFIG_PATH="/opt/homebrew/lib/pkgconfig:$PKG_CONFIG_PATH"
make
```

Arabic font: macOS ships with *Geeza Pro* (works, but Naskh is better). To
install Noto Naskh Arabic:

```bash
brew install --cask font-noto-naskh-arabic
```

---

## 6. Windows

Use **MSYS2** with the MinGW-w64 toolchain.

### Install MSYS2 toolchain

```bash
pacman -S mingw-w64-x86_64-toolchain \
          mingw-w64-x86_64-pkg-config \
          mingw-w64-x86_64-gtk3 \
          mingw-w64-x86_64-glib2 \
          mingw-w64-x86_64-hunspell
```

### Build

```bash
make
./nasiyri.exe
```

The resulting `nasiyri.exe` needs the MinGW DLLs. To make a portable bundle:

```bash
make windist     # copies nasiyri.exe + required DLLs into dist/
```

---

## 7. Build options

### Default

```bash
make
```

Auto-detects optional backends via `pkg-config`.

### Force a backend

```bash
make HAVE_HUNSPELL=1 HAVE_ZIM=0
```

Available flags:

| Flag | Default | Effect |
| :--- | :---: | :--- |
| `HAVE_HUNSPELL` | auto | Hunspell backend |
| `HAVE_ZIM` | auto | libzim backend |
| `HAVE_STARDICT` | auto | StarDict backend |
| `HAVE_LINGVO` | 1 | Lingvo backend (own parser) |
| `HAVE_MDICT` | 1 | MDict backend (own parser) |
| `HAVE_BABYLON` | 1 | Babylon backend (own parser) |

### Debug build

```bash
make CFLAGS="-std=c11 -Wall -Wextra -O0 -g"
```

### Optimized build (default)

`make` already uses `-O3 -flto -fno-plt -DNDEBUG`. For your specific CPU:

```bash
make CFLAGS_EXTRA="-march=native -mtune=native"
```

### Distribution tarball

```bash
make dist
# → nasiyri-1.1-src.tar.gz (sources + LICENSE + COPYING + docs + data/)
```

### Static build (not recommended)

```bash
make static LDFLAGS="-static"
```

Requires static versions of GTK/GLib; usually fails on modern distros.

---

## 8. Verification

### Basic

```bash
./nasiyri --version
# Nasiyri 1.1 (GPL-3.0-or-later)
```

### Bench

```bash
make bench
./nasiyri --bench
# translit: 0.80 ms/run
# suggest:  5.00 ms/run
```

### Backend availability

```bash
NASIYRI_LOG=1 ./nasiyri
# при старте в stderr:
# [nasiyri] hunspell backend: loaded
# [nasiyri] zim backend: loaded
# [nasiyri] stardict backend: disabled (no libstardict)
```

### GUI smoke test

Launch `./nasiyri`. The window title should be
**«Nasiyri — иске имләгә күчергеч»**. Type `китап` → click
**«Иске имләгә күчерү»** → output pane should show `كتاب`.

### Check that the binary is not linked to optional libs

```bash
ldd ./nasiyri | grep -E 'hunspell|zim|stardict'
# empty if no optional backends were built in
```

---

## 9. Troubleshooting

### `Package gtk+-3.0 was not found`

```bash
pkg-config --cflags gtk+-3.0   # should print include flags
```

If empty — install the dev package:

```bash
sudo apt install libgtk-3-dev          # Debian/Ubuntu
sudo dnf install gtk3-devel            # Fedora
sudo pacman -S gtk3                    # Arch
```

### `undefined reference to 'g_module_open'`

`pkg-config` config for GLib is broken. Reinstall `libglib2.0-dev` (Debian)
or `glib2-devel` (Fedora).

### `Hunspell_create failed`

The `.aff` / `.dic` pair is missing. Place it in `data/packs/hunspell-tatar/`
or disable Hunspell:

```bash
make HAVE_HUNSPELL=0
```

### ODT export falls back to TXT

`soffice` is not on `PATH`:

```bash
which soffice
# if empty:
export PATH="/opt/libreoffice/program:$PATH"
```

Or install LibreOffice Writer.

### Arabic renders as `□□□`

Install an Arabic-capable font (see §1). Verify with:

```bash
fc-list | grep -i -E 'naskh|amiri|scheherazade'
```

### `make` fails with `-flto`

Your GCC is too old. Disable LTO:

```bash
make CFLAGS="-std=c11 -O2 -Wall -Wextra" LDFLAGS=""
```

### Segfault at startup

Empty or malformed `data/dict.csv`:

```bash
touch data/dict.csv data/spell_dict.csv
./nasiyri
```

Nasiyri prints warnings for missing dictionaries but should not crash. If it
does, run under `gdb`:

```bash
gdb --args ./nasiyri
(gdb) run
(gdb) bt
```

Report with the backtrace.

---

## 10. Uninstall

### If installed via `make install`

```bash
sudo rm /usr/local/bin/nasiyri
sudo rm -rf /usr/local/share/doc/nasiyri
```

### User files

```bash
rm -rf ~/.config/nasiyri
rm -rf ~/.local/share/nasiyri
```

### Built from source (no install)

```bash
make clean
rm -f nasiyri nasiyri-*.tar.gz
```

---

## 11. Docker

A minimal `Dockerfile` for headless testing:

```dockerfile
FROM ubuntu:24.04
RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y \
    build-essential pkg-config libgtk-3-dev libglib2.0-dev \
    fonts-noto-core fonts-noto-arabic \
    && rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY . .
RUN make && make bench
CMD ["./nasiyri", "--bench"]
```

Build and run:

```bash
docker build -t nasiyri .
docker run --rm nasiyri
```

GUI inside Docker requires X11 forwarding — out of scope for this file.

---

**Nasiyri 1.1** · [README](README.md) · [MANUAL](MANUAL.md) · GPL-3.0-or-later