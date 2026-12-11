#pragma once
#include <filesystem>
#include <string>
#include "nog/logger.hpp"

struct ConvertResult
{
    bool ok = false;
    std::string message; // error text when ok is false
    std::filesystem::path in;
    std::filesystem::path out;
};

class Converter
{
public:
    explicit Converter(const Logger &log) : log_(log) {}
    ConvertResult convert(const std::filesystem::path &in,
                          std::filesystem::path out,
                          bool allowOverride) const;

private:
    const Logger &log_;
};