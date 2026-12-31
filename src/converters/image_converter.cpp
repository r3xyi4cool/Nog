#include "nog/converters/image_converter.hpp"
#include "nog/core/formats.hpp"
#include <Magick++.h>

ConvertResult ImageConverter::convert(const std::filesystem::path &in,
                                      const std::filesystem::path &out) const
{
    ConvertResult r;
    r.in = in;
    r.out = out;

    try
    {
        Magick::Image image;
        image.read(in.string());

        // JPG has no transparency, so put a white background behind it
        if (formatFromExtension(out) == Format::Jpeg)
        {
            image.backgroundColor("white");
            image.alphaChannel(Magick::RemoveAlphaChannel);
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