#pragma once
#include <filesystem>
#include "nog/converter.hpp"
#include "nog/logger.hpp"
#include "nog/registry.hpp"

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