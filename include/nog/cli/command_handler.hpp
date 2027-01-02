#pragma once
#include <string>
#include <vector>
#include "nog/cli/logger.hpp"
#include "nog/core/batch.hpp"
#include "nog/core/converter.hpp"

class CommandHandler
{
public:
    CommandHandler(const Logger &log,
                   bool allowOverride,
                   ConvertOptions options = {},
                   BatchOptions batch = {})
        : log_(log),
          allowOverride_(allowOverride),
          options_(std::move(options)),
          batch_(std::move(batch)) {}

    int run(const std::vector<std::string> &args) const;

private:
    const Logger &log_;
    bool allowOverride_;
    ConvertOptions options_;
    BatchOptions batch_;
};