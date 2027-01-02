#include <catch2/catch_test_macros.hpp>
#include <string>
#include <vector>
#include "nog/cli/cli_parser.hpp"

// builds a fake argc/argv from a list of strings
static ParsedArgs parse(std::vector<std::string> input)
{
    input.insert(input.begin(), "nog"); // argv[0] is the program name
    std::vector<char *> argv;
    for (auto &s : input)
        argv.push_back(s.data());
    CliParser parser;
    return parser.parse(static_cast<int>(argv.size()), argv.data());
}

TEST_CASE("flags are separated from normal arguments")
{
    ParsedArgs r = parse({"convert", "--verbose", "a.png", "b.jpg", "--override"});
    REQUIRE(r.error.empty());
    REQUIRE(r.verbose);
    REQUIRE(r.allowOverride);
    REQUIRE(r.args.size() == 3);
    REQUIRE(r.args[0] == "convert");
}

TEST_CASE("no flags means defaults")
{
    ParsedArgs r = parse({"help"});
    REQUIRE_FALSE(r.verbose);
    REQUIRE_FALSE(r.allowOverride);
}

TEST_CASE("unknown option sets an error")
{
    ParsedArgs r = parse({"help", "--bogus"});
    REQUIRE(r.error == "Unknown option : --bogus");
}

TEST_CASE("version flag is kept as a normal argument")
{
    ParsedArgs r = parse({"--version"});
    REQUIRE(r.error.empty());
    REQUIRE(r.args.size() == 1);
    REQUIRE(r.args[0] == "--version");
}

TEST_CASE("empty argument list gives no error")
{
    ParsedArgs r = parse({});
    REQUIRE(r.error.empty());
    REQUIRE(r.args.empty());
}

TEST_CASE("quality and resize flags are parsed")
{
    ParsedArgs r = parse({"convert", "a.png", "b.jpg", "--quality", "80", "--resize", "800x600"});
    REQUIRE(r.error.empty());
    REQUIRE(r.options.quality.has_value());
    REQUIRE(*r.options.quality == 80);
    REQUIRE(r.options.resize == "800x600");
    REQUIRE(r.args.size() == 3);
}

TEST_CASE("invalid quality values return an error")
{
    REQUIRE_FALSE(parse({"convert", "a.png", "b.jpg", "--quality"}).error.empty());
    REQUIRE_FALSE(parse({"convert", "a.png", "b.jpg", "--quality", "0"}).error.empty());
    REQUIRE_FALSE(parse({"convert", "a.png", "b.jpg", "--quality", "101"}).error.empty());
    REQUIRE_FALSE(parse({"convert", "a.png", "b.jpg", "--quality", "abc"}).error.empty());
    REQUIRE_FALSE(parse({"convert", "a.png", "b.jpg", "--quality", "80px"}).error.empty());
}

TEST_CASE("missing resize value returns an error")
{
    REQUIRE_FALSE(parse({"convert", "a.png", "b.jpg", "--resize"}).error.empty());
}

TEST_CASE("batch flags are parsed")
{
    ParsedArgs r = parse({"convert", "photos", "-r", "--to", "jpg",
                          "--filter", ".png", "--out-dir", "out"});
    REQUIRE(r.error.empty());
    REQUIRE(r.recursive);
    REQUIRE(r.toFormat == "jpg");
    REQUIRE(r.filter == ".png");
    REQUIRE(r.outDir == "out");
    REQUIRE(r.args.size() == 2);
    REQUIRE(r.args[0] == "convert");
    REQUIRE(r.args[1] == "photos");
}

TEST_CASE("long recursive flag is parsed")
{
    ParsedArgs r = parse({"convert", "photos", "--recursive", "--to", "webp"});
    REQUIRE(r.error.empty());
    REQUIRE(r.recursive);
}

TEST_CASE("missing batch flag values return errors")
{
    REQUIRE_FALSE(parse({"convert", "a.png", "--to"}).error.empty());
    REQUIRE_FALSE(parse({"convert", "a.png", "--filter"}).error.empty());
    REQUIRE_FALSE(parse({"convert", "a.png", "--out-dir"}).error.empty());
}