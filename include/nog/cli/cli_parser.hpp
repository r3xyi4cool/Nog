#pragma once
#include <string>
#include <vector>
#include "nog/core/converter.hpp"

struct ParsedArgs
{
    std::vector<std::string> args; // command + values, flags kept out
    bool verbose = false;
    bool allowOverride = false;
    ConvertOptions options;
    std::string error; // non-empty means parsing failed
};

class CliParser
{
public:
    ParsedArgs parse(int argc, char *argv[]) const;
};