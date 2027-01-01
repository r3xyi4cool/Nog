#include <catch2/catch_test_macros.hpp>
#include <filesystem>
#include <Magick++.h>
#include "nog/converters/image_converter.hpp"
#include "nog/core/formats.hpp"

namespace fs = std::filesystem;

namespace
{
struct ImageTempDir
{
    fs::path path;
    ImageTempDir()
    {
        path = fs::temp_directory_path() / "nog_image_tests";
        fs::remove_all(path);
        fs::create_directories(path);
    }
    ~ImageTempDir() { fs::remove_all(path); }
};
} // namespace

TEST_CASE("image converter converts sample png to other formats")
{
    ImageTempDir tmp;
    ImageConverter converter;
    fs::path samplePng = fs::path(NOG_TEST_FILES_DIR) / "photo.png";
    REQUIRE(fs::is_regular_file(samplePng));

    SECTION("png to jpg")
    {
        fs::path out = tmp.path / "out.jpg";
        ConvertResult r = converter.convert(samplePng, out);
        REQUIRE(r.ok);
        REQUIRE(fs::is_regular_file(out));
        REQUIRE(fs::file_size(out) > 0);
        REQUIRE(formatFromHeader(out) == Format::Jpeg);
    }

    SECTION("png to webp")
    {
        fs::path out = tmp.path / "out.webp";
        ConvertResult r = converter.convert(samplePng, out);
        REQUIRE(r.ok);
        REQUIRE(fs::is_regular_file(out));
        REQUIRE(fs::file_size(out) > 0);
        REQUIRE(formatFromHeader(out) == Format::Webp);
    }

    SECTION("png to bmp")
    {
        fs::path out = tmp.path / "out.bmp";
        ConvertResult r = converter.convert(samplePng, out);
        REQUIRE(r.ok);
        REQUIRE(fs::is_regular_file(out));
        REQUIRE(fs::file_size(out) > 0);
        REQUIRE(formatFromHeader(out) == Format::Bmp);
    }

    SECTION("png to tiff")
    {
        fs::path out = tmp.path / "out.tiff";
        ConvertResult r = converter.convert(samplePng, out);
        REQUIRE(r.ok);
        REQUIRE(fs::is_regular_file(out));
        REQUIRE(fs::file_size(out) > 0);
        REQUIRE(formatFromHeader(out) == Format::Tiff);
    }
}

TEST_CASE("image converter converts sample jpg to png")
{
    ImageTempDir tmp;
    ImageConverter converter;
    fs::path sampleJpg = fs::path(NOG_TEST_FILES_DIR) / "photo2.jpg";
    REQUIRE(fs::is_regular_file(sampleJpg));

    fs::path out = tmp.path / "out.png";
    ConvertResult r = converter.convert(sampleJpg, out);
    REQUIRE(r.ok);
    REQUIRE(fs::is_regular_file(out));
    REQUIRE(fs::file_size(out) > 0);
    REQUIRE(formatFromHeader(out) == Format::Png);
}

TEST_CASE("image converter applies quality and resize options")
{
    ImageTempDir tmp;
    ImageConverter converter;
    fs::path samplePng = fs::path(NOG_TEST_FILES_DIR) / "photo.png";
    REQUIRE(fs::is_regular_file(samplePng));

    SECTION("resize constrains output dimensions")
    {
        fs::path out = tmp.path / "resized.png";
        ConvertOptions opts;
        opts.resize = "100x100";
        ConvertResult r = converter.convert(samplePng, out, opts);
        REQUIRE(r.ok);

        Magick::Image img;
        img.read(out.string());
        REQUIRE(img.columns() <= 100);
        REQUIRE(img.rows() <= 100);
    }

    SECTION("lower quality produces smaller jpeg than high quality")
    {
        fs::path lowOut = tmp.path / "low.jpg";
        fs::path highOut = tmp.path / "high.jpg";
        ConvertOptions lowOpts;
        lowOpts.quality = 20;
        ConvertOptions highOpts;
        highOpts.quality = 95;

        REQUIRE(converter.convert(samplePng, lowOut, lowOpts).ok);
        REQUIRE(converter.convert(samplePng, highOut, highOpts).ok);
        REQUIRE(fs::file_size(lowOut) < fs::file_size(highOut));
    }

    SECTION("invalid resize geometry fails cleanly")
    {
        fs::path out = tmp.path / "bad.png";
        ConvertOptions opts;
        opts.resize = "not-a-size";
        ConvertResult r = converter.convert(samplePng, out, opts);
        REQUIRE_FALSE(r.ok);
    }
}
