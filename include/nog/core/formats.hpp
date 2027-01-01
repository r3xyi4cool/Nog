#pragma once
#include <string>
#include <filesystem>

enum class Format { Unknown, Jpeg, Png, Webp, Bmp, Tiff, Pdf, Docx };
Format formatFromExtension(const std::filesystem::path &p);
Format formatFromHeader(const std::filesystem::path &p);
Format detectFormat(const std::filesystem::path &p);
std::string formatLines();
