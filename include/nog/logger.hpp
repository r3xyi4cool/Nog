#pragma once
#include <string>

class Logger
{
public:
    explicit Logger(bool enabled = false) : enabled_(enabled) {}
    void log(const std::string &msg) const;

private:
    bool enabled_;
};