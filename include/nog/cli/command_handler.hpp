#pragma once
#include <string>
#include <vector>
#include "nog/cli/logger.hpp"

class CommandHandler
{
public:
    CommandHandler(const Logger &log, bool allowOverride)
        : log_(log), allowOverride_(allowOverride) {}

    int run(const std::vector<std::string> &args) const;

private:
    const Logger &log_;
    bool allowOverride_;
};