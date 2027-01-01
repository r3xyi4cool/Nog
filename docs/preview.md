# Image Conversion Preview

Example output from converting [`test_files/photo.png`](../test_files/photo.png) (15360 × 8640, 8-bit RGB, 16 MB) into every format supported by `nog`.

## Original Image

![Original photo.png](../test_files/photo.png)

## Format Comparison

| Conversion | Output File | Size | Detected Format |
| --- | --- | ---: | --- |
| Original | `photo.png` | 16 MB | PNG image data, 15360 × 8640 |
| PNG → JPG | `converted/out.jpg` | 3.0 MB | JPEG image data, baseline, 15360 × 8640 |
| PNG → WebP | `converted/out.webp` | 475 KB | WebP (VP8), 15360 × 8640 |
| PNG → BMP | `converted/out.bmp` | 380 MB | PC bitmap, 15360 × 8640 × 24 |
| PNG → TIFF | `converted/out.tiff` | 380 MB | TIFF image data, little-endian |
| JPG → PNG | `converted/from_jpg.png` | 7.6 MB | PNG image data, 15360 × 8640 |
| WebP → PNG | `converted/from_webp.png` | 4.4 MB | PNG image data, 15360 × 8640 |
| BMP → PNG | `converted/from_bmp.png` | 11 MB | PNG image data, 15360 × 8640 |
| TIFF → PNG | `converted/from_tiff.png` | 11 MB | PNG image data, 15360 × 8640 |

> Generated outputs in `test_files/converted/` are gitignored because uncompressed 16K BMP/TIFF files are ~380 MB each (over 800 MB total), and GitHub Markdown does not render BMP/TIFF inline.

## Reproduce Locally

```bash
mkdir -p test_files/converted

./build/nog convert test_files/photo.png test_files/converted/out.jpg --override
./build/nog convert test_files/photo.png test_files/converted/out.webp --override
./build/nog convert test_files/photo.png test_files/converted/out.bmp --override
./build/nog convert test_files/photo.png test_files/converted/out.tiff --override

./build/nog convert test_files/converted/out.jpg test_files/converted/from_jpg.png --override
./build/nog convert test_files/converted/out.webp test_files/converted/from_webp.png --override
./build/nog convert test_files/converted/out.bmp test_files/converted/from_bmp.png --override
./build/nog convert test_files/converted/out.tiff test_files/converted/from_tiff.png --override

# Verify output formats
file test_files/converted/out.* test_files/converted/from_*.png
```

## With Quality & Resize Options

```bash
./build/nog convert test_files/photo.png test_files/converted/preview.jpg --quality 80 --resize 1280x720 --override
./build/nog convert test_files/photo.png test_files/converted/preview.webp --quality 80 --resize 1280x720 --override
```
