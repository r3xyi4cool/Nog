#include "nog/core/registry.hpp"

bool ConverterRegistry::add(Format from, Format to, std::shared_ptr<Converter> converter)
{
    // emplace does not replace an existing entry, .second is false then
    return converters_.emplace(std::make_pair(from, to), converter).second;
}

const Converter *ConverterRegistry::find(Format from, Format to) const
{
    auto it = converters_.find({from, to});
    if (it == converters_.end())
        return nullptr;
    return it->second.get();
}