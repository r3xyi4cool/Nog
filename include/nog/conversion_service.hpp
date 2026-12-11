#pragma once
#include <filesystem>
#include "nog/converter.hpp"
#include "nog/logger.hpp"


class ConversionService
{
public:
    explicit ConversionService(const Logger &log) : log_(log) {}
    ConvertResult convert(const std::filesystem::path &in,
                          std::filesystem::path out,
                          bool allowOverride) const;

private:
    const Logger &log_;
};