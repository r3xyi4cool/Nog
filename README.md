# nog

A fast, lightweight command-line file converter written in C++17.

## Features

- Convert between **PNG, JPG/JPEG, WebP, BMP, and TIFF** using ImageMagick (`Magick++`)
- Automatic format detection by file extension and magic-byte header
- Compression quality control (`--quality <1-100>`)
- Image resizing with aspect-ratio preservation (`--resize <WxH>`)
- Safe output handling (won't overwrite existing files without `--override`, never overwrites the input)
- Transparent regions are flattened onto a white background when converting to JPEG

## Requirements

- CMake 3.20 or newer
- A C++17 compiler
- ImageMagick (`Magick++`) and `pkg-config`
- Git (and internet access on the first build to fetch Catch2)

### Install Dependencies

```bash
# Arch Linux
sudo pacman -S imagemagick pkgconf

# Fedora
sudo dnf install ImageMagick-c++-devel pkgconf-pkg-config

# Ubuntu / Debian
sudo apt install libmagick++-dev pkg-config
```

## Build & Test

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Usage

```text
nog help
nog format
nog history
nog --version
nog convert <input> <output> [options]
```

### Options

| Flag | Description |
| --- | --- |
| `--override` | Replace the output file if it already exists |
| `--quality <1-100>` | Set image compression quality (for lossy formats) |
| `--resize <WxH>` | Resize image using ImageMagick geometry (e.g. `800x600`, `800x600!`) |
| `--verbose` | Print extra diagnostic output |

### Examples

```bash
# Basic conversion
./build/nog convert photo.png photo.jpg

# Convert to WebP with quality and resize
./build/nog convert photo.png photo.webp --quality 80 --resize 800x600

# Replace an existing output file with verbose logging
./build/nog convert photo.png out/photo.tiff --override --verbose
```

**Notes:**
- An output filename without a directory is saved next to the input file.
- The output directory must already exist.

## Project Structure

```text
include/nog/
├── cli/         # Argument parsing, command dispatch, logging
├── core/        # Converter interface, registry, format detection, service
└── converters/  # Format-specific backends (ImageMagick)
src/             # Matching implementation files + main.cpp
tests/           # Catch2 unit and sample-image integration tests
```

## Roadmap

- Batch conversion (multiple files, directories, filtering, recursive `-r`)
- Conversion history file and user config defaults
- Audio conversion via FFmpeg (WAV, MP3, FLAC, AAC, OGG)
- Document conversion via pandoc (Markdown, HTML, TXT, DOCX, PDF output)
- CI pipeline, sanitizers, and cross-platform releases

## License

MIT — see [LICENSE](LICENSE) for details.
