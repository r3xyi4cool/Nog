#include <catch2/catch_test_macros.hpp>
#include <string>
#include "nog/formats.hpp"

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