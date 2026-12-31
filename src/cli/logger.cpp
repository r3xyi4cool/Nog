#include "nog/cli/logger.hpp"
#include <iostream>

void Logger::log(const std::string &msg) const
{
    if (enabled_)
    {
        std::cout << "[verbose] " << msg << std::endl;
    }
}