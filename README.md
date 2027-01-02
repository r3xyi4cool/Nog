# nog

A simple, fast CLI file converter written in C++17.

## Features

- Convert between **PNG, JPG/JPEG, WebP, BMP, and TIFF** (via ImageMagick)
- Format detection by extension and file header
- Batch conversion for multiple files and directories (with `-r` recursive mode and `--filter`)
- Quality (`--quality`) and resize (`--resize`) options
- Safe overwrite handling (`--override`)

## Install

Requires CMake 3.20+, a C++17 compiler, ImageMagick (`Magick++`), and `pkg-config`.

```bash
# Arch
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

```bash
# Single file
nog convert photo.png photo.jpg

# With quality and resize
nog convert photo.png photo.webp --quality 80 --resize 800x600

# Multiple files
nog convert a.png b.png --to jpg --out-dir ./out

# Whole directory (recursive + filtered)
nog convert ./photos -r --filter "*.png" --to webp --out-dir ./out
```

### Options

| Flag | Description |
| --- | --- |
| `--to <fmt>` | Target format for batch mode (`jpg`, `png`, `webp`, `bmp`, `tiff`) |
| `--out-dir <dir>` | Output directory for batch mode |
| `--filter <pat>` | Filter batch inputs by extension or wildcard (e.g. `.png`, `*.png`) |
| `-r`, `--recursive` | Include subdirectories in batch mode |
| `--quality <1-100>` | Image compression quality |
| `--resize <WxH>` | Resize image (e.g. `800x600`) |
| `--override` | Replace existing output files |
| `--verbose` | Print extra logs |

Other commands: `nog help`, `nog format`, `nog history`, `nog --version`.

## Roadmap

- Persistent history & config file
- Audio conversion (FFmpeg)
- Document conversion (pandoc)
- CI & cross-platform releases

## License

MIT — see [LICENSE](LICENSE).
