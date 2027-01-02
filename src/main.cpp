#include "nog/cli/cli_parser.hpp"
#include "nog/cli/command_handler.hpp"
#include "nog/cli/logger.hpp"
#include <iostream>
#include <Magick++.h>

int main(int argc, char *argv[])
{
    Magick::InitializeMagick(argv[0]);
    CliParser parser;
    ParsedArgs parsed = parser.parse(argc, argv);

    if (!parsed.error.empty())
    {
        std::cerr << parsed.error << std::endl;
        return 1;
    }

    Logger log(parsed.verbose);
    BatchOptions batch;
    batch.toFormat = parsed.toFormat;
    batch.filter = parsed.filter;
    batch.outDir = parsed.outDir;
    batch.recursive = parsed.recursive;
    CommandHandler handler(log, parsed.allowOverride, parsed.options, batch);
    return handler.run(parsed.args);
}