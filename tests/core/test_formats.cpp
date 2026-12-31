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
    REQUIRE(text.find("jpeg") != std::string::npos);
    REQUIRE(text.find("docx") != std::string::npos);
    REQUIRE(text.find("pdf") != std::string::npos);
}

TEST_CASE("format from extension")
{
    REQUIRE(formatFromExtension("a.png") == Format::Png);
    REQUIRE(formatFromExtension("a.JPG") == Format::Jpeg);
    REQUIRE(formatFromExtension("a.jpeg") == Format::Jpeg);
    REQUIRE(formatFromExtension("a.xyz") == Format::Unknown);
    REQUIRE(formatFromExtension("noextension") == Format::Unknown);
}

TEST_CASE("format from header when there is no extension")
{
    std::filesystem::path p = std::filesystem::temp_directory_path() / "nog_header_test";
    std::ofstream(p, std::ios::binary) << "%PDF-1.7";

    REQUIRE(detectFormat(p) == Format::Pdf);

    std::ofstream(p, std::ios::binary) << "hello";
    REQUIRE(detectFormat(p) == Format::Unknown);

    std::filesystem::remove(p);
}