#include <catch2/catch_test_macros.hpp>
#include <filesystem>
#include <fstream>
#include "nog/cli/logger.hpp"
#include "nog/core/batch.hpp"
#include "nog/core/conversion_service.hpp"

namespace fs = std::filesystem;

namespace
{
struct MockOkConverter : Converter
{
    ConvertResult convert(const fs::path &in,
                          const fs::path &out,
                          const ConvertOptions &) const override
    {
        ConvertResult r;
        r.ok = true;
        r.in = in;
        r.out = out;
        return r;
    }
};

const ConverterRegistry &batchRegistry()
{
    static ConverterRegistry registry;
    static bool initialized = false;
    if (!initialized)
    {
        registry.add(Format::Png, Format::Jpeg, std::make_shared<MockOkConverter>());
        initialized = true;
    }
    return registry;
}

struct BatchTempDir
{
    fs::path path;
    BatchTempDir()
    {
        path = fs::temp_directory_path() / "nog_batch_tests";
        fs::remove_all(path);
        fs::create_directories(path);
    }
    ~BatchTempDir() { fs::remove_all(path); }

    fs::path makeFile(const fs::path &rel)
    {
        fs::path p = path / rel;
        fs::create_directories(p.parent_path());
        std::ofstream(p) << "data";
        return p;
    }
};
} // namespace

TEST_CASE("filter matches extension and wildcard patterns")
{
    REQUIRE(matchesFilter("photo.PNG", ""));
    REQUIRE(matchesFilter("photo.PNG", ".png"));
    REQUIRE(matchesFilter("photo.png", "png"));
    REQUIRE_FALSE(matchesFilter("photo.jpg", ".png"));
    REQUIRE(matchesFilter("img_01.png", "img_*.png"));
    REQUIRE(matchesFilter("img_02.png", "img_0?.png"));
    REQUIRE_FALSE(matchesFilter("doc_01.png", "img_*.png"));
}

TEST_CASE("batch converts multiple explicit input files")
{
    BatchTempDir tmp;
    Logger log(false);
    ConversionService service(log, batchRegistry());

    fs::path a = tmp.makeFile("a.png");
    fs::path b = tmp.makeFile("b.png");
    fs::path outDir = tmp.path / "out";
    fs::create_directories(outDir);

    BatchOptions batch;
    batch.toFormat = "jpg";
    batch.outDir = outDir;

    BatchSummary s = convertBatch(service, {a, b}, batch, false);
    REQUIRE(s.succeeded == 2);
    REQUIRE(s.failed == 0);
    REQUIRE(s.errors.empty());
    REQUIRE(s.results[0].out == outDir / "a.jpg");
    REQUIRE(s.results[1].out == outDir / "b.jpg");
}

TEST_CASE("directory conversion respects recursive flag and filter")
{
    BatchTempDir tmp;
    Logger log(false);
    ConversionService service(log, batchRegistry());

    tmp.makeFile("top.png");
    tmp.makeFile("skip.txt");
    tmp.makeFile("sub/nested.png");

    SECTION("non-recursive skips subdirectories")
    {
        BatchOptions batch;
        batch.toFormat = ".jpg";
        batch.filter = ".png";

        BatchSummary s = convertBatch(service, {tmp.path}, batch, false);
        REQUIRE(s.succeeded == 1);
        REQUIRE(s.failed == 0);
    }

    SECTION("recursive includes subdirectories")
    {
        BatchOptions batch;
        batch.toFormat = "jpg";
        batch.filter = "*.png";
        batch.recursive = true;

        BatchSummary s = convertBatch(service, {tmp.path}, batch, false);
        REQUIRE(s.succeeded == 2);
        REQUIRE(s.failed == 0);
    }
}

TEST_CASE("batch continues on error and reports summary")
{
    BatchTempDir tmp;
    Logger log(false);
    ConversionService service(log, batchRegistry());

    fs::path good = tmp.makeFile("good.png");
    fs::path unsupported = tmp.makeFile("notes.txt");
    fs::path missing = tmp.path / "missing.png";

    BatchOptions batch;
    batch.toFormat = "jpg";

    BatchSummary s = convertBatch(service, {good, unsupported, missing}, batch, false);
    REQUIRE(s.succeeded == 1);
    REQUIRE(s.failed == 2);
    REQUIRE(s.errors.size() == 2);
}

TEST_CASE("batch fails cleanly when out-dir does not exist")
{
    BatchTempDir tmp;
    Logger log(false);
    ConversionService service(log, batchRegistry());

    fs::path good = tmp.makeFile("good.png");
    BatchOptions batch;
    batch.toFormat = "jpg";
    batch.outDir = tmp.path / "does_not_exist";

    BatchSummary s = convertBatch(service, {good}, batch, false);
    REQUIRE(s.succeeded == 0);
    REQUIRE(s.failed == 1);
    REQUIRE_FALSE(s.errors.empty());
}
