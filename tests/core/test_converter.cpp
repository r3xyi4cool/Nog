#include <catch2/catch_test_macros.hpp>
#include <filesystem>
#include <fstream>
#include "nog/core/conversion_service.hpp"
#include "nog/cli/logger.hpp"

namespace fs = std::filesystem;
// pretends to convert, the sample files here are not real images
struct OkConverter : Converter
{
    ConvertResult convert(const fs::path &in, const fs::path &out,
                          const ConvertOptions &) const override
    {
        ConvertResult r;
        r.ok = true;
        r.in = in;
        r.out = out;
        return r;
    }
};

static const ConverterRegistry &testRegistry()
{
    static ConverterRegistry registry;
    registry.add(Format::Png, Format::Jpeg, std::make_shared<OkConverter>());
    return registry;
}

// creates a fresh temp folder, removes it when the test ends
struct TempDir
{
    fs::path path;
    TempDir()
    {
        path = fs::temp_directory_path() / "nog_tests";
        fs::remove_all(path);
        fs::create_directories(path);
    }
    ~TempDir() { fs::remove_all(path); }

    fs::path makeFile(const std::string &name)
    {
        fs::path p = path / name;
        std::ofstream(p) << "data";
        return p;
    }
};

TEST_CASE("valid conversion succeeds")
{
    TempDir tmp;
    Logger log(false);
    ConversionService c(log, testRegistry());
    fs::path in = tmp.makeFile("a.png");

    ConvertResult r = c.convert(in, tmp.path / "b.jpg", false);
    REQUIRE(r.ok);
    REQUIRE(r.in == in);
    REQUIRE(r.out == tmp.path / "b.jpg");
}

TEST_CASE("missing input file is rejected")
{
    TempDir tmp;
    Logger log(false);
    ConversionService c(log, testRegistry());

    ConvertResult r = c.convert(tmp.path / "nope.png", tmp.path / "b.jpg", false);
    REQUIRE_FALSE(r.ok);
    REQUIRE(r.message.rfind("Input file not found", 0) == 0);
}

TEST_CASE("input that is a folder is rejected")
{
    TempDir tmp;
    Logger log(false);
    ConversionService c(log, testRegistry());

    ConvertResult r = c.convert(tmp.path, tmp.path / "b.jpg", false);
    REQUIRE_FALSE(r.ok);
}

TEST_CASE("output folder must exist")
{
    TempDir tmp;
    Logger log(false);
    ConversionService c(log, testRegistry());
    fs::path in = tmp.makeFile("a.png");

    ConvertResult r = c.convert(in, tmp.path / "missing" / "b.jpg", false);
    REQUIRE_FALSE(r.ok);
    REQUIRE(r.message.rfind("Output folder does not exist", 0) == 0);
}

TEST_CASE("output cannot be the same file as the input")
{
    TempDir tmp;
    Logger log(false);
    ConversionService c(log, testRegistry());
    fs::path in = tmp.makeFile("a.png");

    ConvertResult r = c.convert(in, in, true); // even with override
    REQUIRE_FALSE(r.ok);
    REQUIRE(r.message == "Output file cannot be the same as the input file.");
}

TEST_CASE("existing output needs --override")
{
    TempDir tmp;
    Logger log(false);
    ConversionService c(log, testRegistry());
    fs::path in = tmp.makeFile("a.png");
    fs::path out = tmp.makeFile("b.jpg");

    SECTION("without override it fails")
    {
        ConvertResult r = c.convert(in, out, false);
        REQUIRE_FALSE(r.ok);
        REQUIRE(r.message.find("Use --override to replace it.") != std::string::npos);
    }
    SECTION("with override it succeeds")
    {
        ConvertResult r = c.convert(in, out, true);
        REQUIRE(r.ok);
    }
}

TEST_CASE("output name only is placed next to the input")
{
    TempDir tmp;
    Logger log(false);
    ConversionService c(log, testRegistry());
    fs::path in = tmp.makeFile("a.png");

    ConvertResult r = c.convert(in, "b.jpg", false);
    REQUIRE(r.ok);
    REQUIRE(r.out == tmp.path / "b.jpg");
}