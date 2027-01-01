#pragma once
#include "nog/core/converter.hpp"

class ImageConverter : public Converter
{
public:
    ConvertResult convert(const std::filesystem::path &in,
                          const std::filesystem::path &out,
                          const ConvertOptions &options = {}) const override;
};