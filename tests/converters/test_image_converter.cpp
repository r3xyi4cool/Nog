#include <catch2/catch_test_macros.hpp>
#include <filesystem>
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
