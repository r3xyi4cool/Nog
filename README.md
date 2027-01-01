# nog

A small command-line file converter written in C++17.

## Status

- **Phase 1: done.** Single-file prototype with argument parsing, validation checks and basic commands.
- **Phase 2: done.** CMake build, modules (logger, CLI parser, conversion service, command handler) and tests.
- **Phase 3: done.** `Converter` interface, converter registry, format detection (extension, then file header) and tests.
- **Phase 4: in progress.** Image conversion with ImageMagick.
  - [x] Choose a library
  - [x] PNG ⇄ JPG/JPEG
  - [x] BMP
  - [x] WebP
  - [x] TIFF
  - [x] Tests with sample images
  - [ ] Quality and resize options

Supported conversions so far: **PNG ⇄ JPG/JPEG ⇄ WebP ⇄ BMP ⇄ TIFF**.

**Next up:** Finish Phase 4 (quality and resize options), then start **Phase 5: Batch conversion** (multiple files, directories, filtering, recursive `-r`, summary).

## Requirements

- CMake 3.20 or newer
- A C++17 compiler
- ImageMagick (Magick++) and pkg-config
- Git and internet access on the first build, to download Catch2

Install ImageMagick:

    sudo pacman -S imagemagick                       # Arch
    sudo dnf install ImageMagick-c++-devel           # Fedora
    sudo apt install libmagick++-dev pkg-config      # Ubuntu / Debian

## Build

    cmake -S . -B build
    cmake --build build

## Test

    ctest --test-dir build --output-on-failure

## Usage

    ./build/nog help
    ./build/nog format
    ./build/nog --version
    ./build/nog convert <input> <output> [--override] [--verbose]

Example:

    ./build/nog convert photo.png photo.jpg

- An output name without a folder is saved next to the input file.
- The output folder must already exist.
- `--override` replaces an existing output file.
- Transparent areas become white when converting to JPG.