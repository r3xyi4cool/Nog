#include <algorithm>
#include <cctype>
#include <fstream>
#include "nog/core/formats.hpp"

std::string formatLines()
{
    return " | Image Files : jpg ,jpeg ,png ,webp ,bmp ,tiff \n"
           " | Documents   : docx ,pdf \n";
}

Format formatFromExtension(const std::filesystem::path &p)
{
    std::string ext = p.extension().string(); // for example ".PNG"

    // make it lowercase
    std::transform(ext.begin(), ext.end(), ext.begin(),
                   [](unsigned char c)
                   { return static_cast<char>(std::tolower(c)); });

    if (ext == ".jpg" || ext == ".jpeg")
        return Format::Jpeg;
    if (ext == ".png")
        return Format::Png;
    if (ext == ".webp")
        return Format::Webp;
    if (ext == ".bmp")
        return Format::Bmp;
    if (ext == ".tif" || ext == ".tiff")
        return Format::Tiff;
    if (ext == ".pdf")
        return Format::Pdf;
    if (ext == ".docx")
        return Format::Docx;

    return Format::Unknown;
}

Format formatFromHeader(const std::filesystem::path &p)
{
    std::ifstream file(p, std::ios::binary);
    if (!file)
        return Format::Unknown;

    // read the first 12 bytes
    char head[12] = {};
    file.read(head, sizeof(head));
    std::string data(head, static_cast<std::size_t>(file.gcount()));

    if (data.rfind("\x89PNG", 0) == 0)
        return Format::Png;
    if (data.rfind("\xFF\xD8\xFF", 0) == 0)
        return Format::Jpeg;
    if (data.rfind("%PDF-", 0) == 0)
        return Format::Pdf;
    if (data.size() == 12 && data.rfind("RIFF", 0) == 0 && data.compare(8, 4, "WEBP") == 0)
        return Format::Webp;
    if (data.size() >= 2 && data[0] == 'B' && data[1] == 'M')
        return Format::Bmp;
    if (data.size() >= 4 &&
        ((data[0] == 'I' && data[1] == 'I' && data[2] == '*' && data[3] == '\0') ||
         (data[0] == 'M' && data[1] == 'M' && data[2] == '\0' && data[3] == '*')))
        return Format::Tiff;

    return Format::Unknown;
}

Format detectFormat(const std::filesystem::path &p)
{
    Format f = formatFromExtension(p);
    if (f != Format::Unknown)
        return f;
    return formatFromHeader(p);
}