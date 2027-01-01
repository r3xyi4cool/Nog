#include "nog/cli/cli_parser.hpp"
#include <stdexcept>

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
        else if (a == "--quality")
        {
            if (i + 1 >= argc)
            {
                r.error = "Missing value for --quality (expected 1-100)";
                return r;
            }
            std::string val = argv[++i];
            try
            {
                std::size_t pos = 0;
                int q = std::stoi(val, &pos);
                if (pos != val.size() || q < 1 || q > 100)
                {
                    r.error = "Invalid --quality value : " + val + " (expected 1-100)";
                    return r;
                }
                r.options.quality = q;
            }
            catch (const std::exception &)
            {
                r.error = "Invalid --quality value : " + val + " (expected 1-100)";
                return r;
            }
        }
        else if (a == "--resize")
        {
            if (i + 1 >= argc)
            {
                r.error = "Missing value for --resize (expected WxH, e.g. 800x600)";
                return r;
            }
            std::string val = argv[++i];
            if (val.empty())
            {
                r.error = "Invalid --resize value : expected WxH, e.g. 800x600";
                return r;
            }
            r.options.resize = val;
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