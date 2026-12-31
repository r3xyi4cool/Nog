#pragma once
#include <filesystem>
#include "nog/core/converter.hpp"
#include "nog/cli/logger.hpp"
#include "nog/core/registry.hpp"

class ConversionService
{
public:
    ConversionService(const Logger &log, const ConverterRegistry &registry)
        : log_(log), registry_(registry) {}
    ConvertResult convert(const std::filesystem::path &in,
                          std::filesystem::path out,
                          bool allowOverride) const;

private:
    const Logger &log_;
    const ConverterRegistry &registry_;
};