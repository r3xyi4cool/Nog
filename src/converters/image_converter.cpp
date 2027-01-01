#include "nog/converters/image_converter.hpp"
#include "nog/core/formats.hpp"
#include <Magick++.h>

ConvertResult ImageConverter::convert(const std::filesystem::path &in,
                                      const std::filesystem::path &out,
                                      const ConvertOptions &options) const
{
    ConvertResult r;
    r.in = in;
    r.out = out;

    try
    {
        Magick::Image image;
        image.read(in.string());

        if (!options.resize.empty())
        {
            Magick::Geometry geom(options.resize);
            if (!geom.isValid())
            {
                r.message = "Invalid resize geometry : " + options.resize;
                return r;
            }
            image.resize(geom);
        }

        // JPG has no transparency, so put a white background behind it
        if (formatFromExtension(out) == Format::Jpeg)
        {
            image.backgroundColor("white");
            image.alphaChannel(Magick::RemoveAlphaChannel);
        }

        if (options.quality.has_value())
        {
            image.quality(static_cast<std::size_t>(*options.quality));
        }

        image.write(out.string());
        r.ok = true;
    }
    catch (const Magick::Exception &e)
    {
        r.message = std::string("Conversion failed : ") + e.what();
    }

    return r;
}