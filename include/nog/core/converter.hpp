#pragma once
#include <filesystem>
#include <optional>
#include <string>

struct ConvertOptions
{
    std::optional<int> quality; // 1-100 for lossy image formats
    std::string resize;         // ImageMagick geometry, e.g. "800x600"
};

struct ConvertResult
{
    bool ok = false;
    std::string message; // error text when ok is false
    std::filesystem::path in;
    std::filesystem::path out;
};

// every converter inherits from this this is like a template for all converstions
class Converter
{
public:
    virtual ~Converter() = default;

    virtual ConvertResult convert(const std::filesystem::path &in,
                                  const std::filesystem::path &out,
                                  const ConvertOptions &options = {}) const = 0;
};