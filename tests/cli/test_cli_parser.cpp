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