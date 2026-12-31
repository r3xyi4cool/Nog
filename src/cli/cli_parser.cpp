#include "nog/cli/cli_parser.hpp"

ParsedArgs CliParser::parse(int argc, char *argv[]) const
{
    ParsedArgs r;

    for (int i = 1; i < argc; i++)
    {
        std::string a = argv[i];
        if (a == "--verbose")
        {
            r.verbose = true;
        }
        else if (a == "--override")
        {
            r.allowOverride = true;
        }
        else if (a.rfind("--", 0) == 0 && a != "--version")
        {
            r.error = "Unknown option : " + a;
            return r;
        }
        else
        {
            r.args.push_back(a);
        }
    }
    return r;
}