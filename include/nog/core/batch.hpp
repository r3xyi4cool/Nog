#pragma once
#include <filesystem>
#include <string>
#include <vector>
#include "nog/core/conversion_service.hpp"
#include "nog/core/converter.hpp"

struct BatchOptions
{
    std::string toFormat;         // target extension, e.g. "jpg" or ".jpg"
    std::string filter;           // extension (".png") or wildcard ("img_*.png")
    std::filesystem::path outDir; // empty means save next to each input file
    bool recursive = false;
};

struct BatchSummary
{
    int succeeded = 0;
    int failed = 0;
    std::vector<ConvertResult> results;
    std::vector<std::string> errors;
};

bool matchesFilter(const std::filesystem::path &p, const std::string &filter);

std::vector<std::filesystem::path> collectInputs(
    const std::vector<std::filesystem::path> &inputs,
    bool recursive,
    const std::string &filter,
    std::vector<std::string> &errors);

BatchSummary convertBatch(
    const ConversionService &service,
    const std::vector<std::filesystem::path> &inputs,
    const BatchOptions &batch,
    bool allowOverride,
    const ConvertOptions &convertOptions = {});
