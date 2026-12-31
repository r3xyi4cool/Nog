#pragma once
#include <map>
#include <memory>
#include <utility>
#include "nog/core/converter.hpp"
#include "nog/core/formats.hpp"

class ConverterRegistry
{
public:
    bool add(Format from, Format to, std::shared_ptr<Converter> converter);
    const Converter *find(Format from, Format to) const;

private:
    std::map<std::pair<Format, Format>, std::shared_ptr<Converter>> converters_;
};