#include <catch2/catch_test_macros.hpp>
#include <string>
#include <vector>
#include "nog/cli/command_handler.hpp"

static int run(std::vector<std::string> args, bool allowOverride = false)
{
    Logger log(false);
    CommandHandler handler(log, allowOverride);
    return handler.run(args);
}

TEST_CASE("valid commands return 0")
{
    REQUIRE(run({"help"}) == 0);
    REQUIRE(run({"history"}) == 0);
    REQUIRE(run({"format"}) == 0);
    REQUIRE(run({"--version"}) == 0);
    REQUIRE(run({"-v"}) == 0);
}

TEST_CASE("no arguments returns 1")
{
    REQUIRE(run({}) == 1);
}

TEST_CASE("unknown command returns 1")
{
    REQUIRE(run({"banana"}) == 1);
}

TEST_CASE("wrong argument count returns 1")
{
    REQUIRE(run({"help", "extra"}) == 1);
    REQUIRE(run({"history", "extra"}) == 1);
    REQUIRE(run({"format", "extra"}) == 1);
    REQUIRE(run({"--version", "extra"}) == 1);
    REQUIRE(run({"convert"}) == 1);
    REQUIRE(run({"convert", "a.png"}) == 1);
    REQUIRE(run({"convert", "a.png", "b.jpg", "c.pdf"}) == 1);
}

TEST_CASE("convert with a missing input returns 1")
{
    REQUIRE(run({"convert", "definitely_missing.png", "b.jpg"}) == 1);
}