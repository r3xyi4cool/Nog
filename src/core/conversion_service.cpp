#include "nog/core/conversion_service.hpp"
#include <system_error>

namespace fs = std::filesystem;

ConvertResult ConversionService::convert(const fs::path &in, fs::path out,
                                 bool allowOverride,
                                 const ConvertOptions &options) const
{
    ConvertResult r;
    r.in = in;
    std::error_code ec; // so the checks never throw an error

    if (!fs::is_regular_file(in, ec)) // the input must be a real file
    {
        r.message = "Input file not found : " + in.string();
        return r;
    }
    log_.log("Input file found : " + in.string());

    if (!out.has_parent_path()) // no folder given, so use the same folder as the input
    {
        out = in.parent_path() / out;
        log_.log("No output path given, using : " + out.string());
    }
    r.out = out;

    fs::path outDir = out.parent_path(); // the output folder has to exist
    if (!outDir.empty() && !fs::is_directory(outDir, ec))
    {
        r.message = "Output folder does not exist : " + outDir.string();
        return r;
    }

    if (fs::exists(out, ec) && fs::equivalent(in, out, ec)) // never overwrite the input
    {
        r.message = "Output file cannot be the same as the input file.";
        return r;
    }

    if (fs::exists(out, ec)) // output already there, needs --override
    {
        if (!allowOverride)
        {
            r.message = "Output file already exists : " + out.string() +
                        "\nUse --override to replace it.";
            return r;
        }
        log_.log("Output exists, --override given, it will be replaced");
    }

    const Converter *converter = registry_.find(detectFormat(in), formatFromExtension(out));
    if (!converter)
    {
        r.message = "No converter for these formats : " + in.string() + " -> " + out.string();
        return r;
    }
    return converter->convert(in, out, options);
}