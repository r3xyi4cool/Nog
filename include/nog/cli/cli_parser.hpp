#pragma once
#include <string>
#include <vector>

struct ParsedArgs
{
    std::vector<std::string> args; // command + values, flags kept out
    bool verbose = false;
    bool allowOverride = false;
    std::string error; // non-empty means parsing failed
};

class CliParser
{
public:
    ParsedArgs parse(int argc, char *argv[]) const;
};