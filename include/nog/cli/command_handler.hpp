#pragma once
#include <string>
#include <vector>
#include "nog/cli/logger.hpp"
#include "nog/core/converter.hpp"

class CommandHandler
{
public:
    CommandHandler(const Logger &log, bool allowOverride, ConvertOptions options = {})
        : log_(log), allowOverride_(allowOverride), options_(std::move(options)) {}

    int run(const std::vector<std::string> &args) const;

private:
    const Logger &log_;
    bool allowOverride_;
    ConvertOptions options_;
};