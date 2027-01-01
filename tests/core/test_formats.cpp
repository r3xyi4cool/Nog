#include <catch2/catch_test_macros.hpp>
#include <string>
#include <filesystem>
#include <fstream>
#include "nog/core/formats.hpp"

TEST_CASE("format list contains the supported formats")
{
    std::string text = formatLines();
    REQUIRE(text.find("jpg") != std::string::npos);
    REQUIRE(text.find("png") != std::string::npos);
    REQUIRE(text.find("webp") != std::string::npos);
    REQUIRE(text.find("bmp") != std::string::npos);
    REQUIRE(text.find("tiff") != std::string::npos);
    REQUIRE(text.find("jpeg") != std::string::npos);
    REQUIRE(text.find("docx") != std::string::npos);
    REQUIRE(text.find("pdf") != std::string::npos);
}

TEST_CASE("format from extension")
{
    REQUIRE(formatFromExtension("a.png") == Format::Png);
    REQUIRE(formatFromExtension("a.JPG") == Format::Jpeg);
    REQUIRE(formatFromExtension("a.jpeg") == Format::Jpeg);
    REQUIRE(formatFromExtension("a.webp") == Format::Webp);
    REQUIRE(formatFromExtension("a.bmp") == Format::Bmp);
    REQUIRE(formatFromExtension("a.tif") == Format::Tiff);
    REQUIRE(formatFromExtension("a.TIFF") == Format::Tiff);
    REQUIRE(formatFromExtension("a.xyz") == Format::Unknown);
    REQUIRE(formatFromExtension("noextension") == Format::Unknown);
}

TEST_CASE("format from header when there is no extension")
{
    std::filesystem::path p = std::filesystem::temp_directory_path() / "nog_header_test";
    std::ofstream(p, std::ios::binary) << "%PDF-1.7";

    REQUIRE(detectFormat(p) == Format::Pdf);

    std::ofstream(p, std::ios::binary).write("BM\x00\x00\x00\x00", 6);
    REQUIRE(detectFormat(p) == Format::Bmp);

    std::ofstream(p, std::ios::binary).write("II*\0", 4);
    REQUIRE(detectFormat(p) == Format::Tiff);

    std::ofstream(p, std::ios::binary).write("MM\0*", 4);
    REQUIRE(detectFormat(p) == Format::Tiff);

    std::ofstream(p, std::ios::binary).write("RIFF\x00\x00\x00\x00WEBP", 12);
    REQUIRE(detectFormat(p) == Format::Webp);

    std::ofstream(p, std::ios::binary) << "hello";
    REQUIRE(detectFormat(p) == Format::Unknown);

    std::filesystem::remove(p);
}