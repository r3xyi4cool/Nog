#include "nog/core/batch.hpp"
#include <algorithm>
#include <cctype>
#include <system_error>

namespace fs = std::filesystem;

namespace
{
std::string toLower(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c)
                   { return static_cast<char>(std::tolower(c)); });
    return s;
}

bool wildcardMatch(const std::string &pattern, const std::string &text)
{
    std::size_t pi = 0, ti = 0;
    std::size_t star = std::string::npos, match = 0;

    while (ti < text.size())
    {
        if (pi < pattern.size() && (pattern[pi] == '?' || pattern[pi] == text[ti]))
        {
            ++pi;
            ++ti;
        }
        else if (pi < pattern.size() && pattern[pi] == '*')
        {
            star = pi++;
            match = ti;
        }
        else if (star != std::string::npos)
        {
            pi = star + 1;
            ti = ++match;
        }
        else
        {
            return false;
        }
    }

    while (pi < pattern.size() && pattern[pi] == '*')
        ++pi;

    return pi == pattern.size();
}
} // namespace

bool matchesFilter(const fs::path &p, const std::string &filter)
{
    if (filter.empty())
        return true;

    std::string f = toLower(filter);
    if (f.find('*') != std::string::npos || f.find('?') != std::string::npos)
        return wildcardMatch(f, toLower(p.filename().string()));

    if (f[0] != '.')
        f = "." + f;

    return toLower(p.extension().string()) == f;
}

std::vector<fs::path> collectInputs(const std::vector<fs::path> &inputs,
                                    bool recursive,
                                    const std::string &filter,
                                    std::vector<std::string> &errors)
{
    std::vector<fs::path> files;
    std::error_code ec;

    for (const auto &input : inputs)
    {
        if (fs::is_regular_file(input, ec))
        {
            if (matchesFilter(input, filter))
                files.push_back(input);
        }
        else if (fs::is_directory(input, ec))
        {
            if (recursive)
            {
                for (const auto &entry : fs::recursive_directory_iterator(input, ec))
                {
                    if (entry.is_regular_file(ec) && matchesFilter(entry.path(), filter))
                        files.push_back(entry.path());
                }
            }
            else
            {
                for (const auto &entry : fs::directory_iterator(input, ec))
                {
                    if (entry.is_regular_file(ec) && matchesFilter(entry.path(), filter))
                        files.push_back(entry.path());
                }
            }
        }
        else
        {
            errors.push_back("Input not found : " + input.string());
        }
    }

    return files;
}

BatchSummary convertBatch(const ConversionService &service,
                          const std::vector<fs::path> &inputs,
                          const BatchOptions &batch,
                          bool allowOverride,
                          const ConvertOptions &convertOptions)
{
    BatchSummary summary;

    std::string ext = toLower(batch.toFormat);
    if (!ext.empty() && ext[0] == '.')
        ext.erase(0, 1);

    if (ext.empty())
    {
        summary.failed = 1;
        summary.errors.push_back("Target format (--to) cannot be empty.");
        return summary;
    }

    std::error_code ec;
    if (!batch.outDir.empty() && !fs::is_directory(batch.outDir, ec))
    {
        summary.failed = 1;
        summary.errors.push_back("Output folder does not exist : " + batch.outDir.string());
        return summary;
    }

    std::vector<fs::path> files =
        collectInputs(inputs, batch.recursive, batch.filter, summary.errors);
    summary.failed += static_cast<int>(summary.errors.size());

    for (const auto &in : files)
    {
        fs::path outDir = batch.outDir.empty() ? in.parent_path() : batch.outDir;
        fs::path out = outDir / (in.stem().string() + "." + ext);

        ConvertResult r = service.convert(in, out, allowOverride, convertOptions);
        summary.results.push_back(r);
        if (r.ok)
        {
            ++summary.succeeded;
        }
        else
        {
            ++summary.failed;
            summary.errors.push_back(in.string() + " : " + r.message);
        }
    }

    return summary;
}
