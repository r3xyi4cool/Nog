#include "nog/cli_parser.hpp"
#include "nog/command_handler.hpp"
#include "nog/logger.hpp"
#include <iostream>

int main(int argc, char *argv[])
{
    CliParser parser;
    ParsedArgs parsed = parser.parse(argc, argv);

    if (!parsed.error.empty())
    {
        std::cerr << parsed.error << std::endl;
        return 1;
    }

    Logger log(parsed.verbose);
    CommandHandler handler(log, parsed.allowOverride);
    return handler.run(parsed.args);
}