#include "nog/cli/command_handler.hpp"
#include "nog/core/conversion_service.hpp"
#include "nog/core/formats.hpp"
#include "nog/converters/image_converter.hpp"
#include <memory>
#include <iostream>

using std::cerr;
using std::cout;
using std::endl;

int CommandHandler::run(const std::vector<std::string> &args) const
{
    if (args.empty())
    {
        cerr << "No arguments provided. Type 'nog help' for help." << endl;
        return 1;
    }

    std::string s = args[0];
    log_.log("Command : " + s);

    if (s == "help")
    {
        if (args.size() != 1)
        {
            cerr << "Wrong Command, Usage : nog help" << endl;
            return 1;
        }
        cout << "These are the available commands: " << endl;
        cout << " To convert File           | nog convert <from> <to> [--override]" << endl;
        cout << " To View Previous History  | nog history " << endl;
        cout << " Supported File Formats    | nog format" << endl;
        cout << " Show Version              | nog --version" << endl;
        cout << endl;
        cout << "Options (can be used with any command):" << endl;
        cout << " --verbose          Show extra details" << endl;
        cout << " --override         Replace the output file if it already exists" << endl;
        cout << " --quality <1-100>  Image compression quality (e.g. --quality 80)" << endl;
        cout << " --resize <WxH>     Resize image geometry (e.g. --resize 800x600)" << endl;
    }
    else if (s == "convert")
    {
        if (args.size() != 3)
        {
            cerr << "Wrong Command, Usage : nog convert <from> <to> [--override]" << endl;
            return 1;
        }

        ConverterRegistry registry;
        auto images = std::make_shared<ImageConverter>();
        const std::vector<Format> imageFormats = {
            Format::Png, Format::Jpeg, Format::Webp, Format::Bmp, Format::Tiff};
        for (Format from : imageFormats)
        {
            for (Format to : imageFormats)
            {
                if (from != to)
                    registry.add(from, to, images);
            }
        }

        ConversionService converter(log_, registry);
        ConvertResult r = converter.convert(args[1], args[2], allowOverride_, options_);
        if (!r.ok)
        {
            cerr << r.message << endl;
            return 1;
        }
        cout << r.in.string() << " -> " << r.out.string() << endl;
    }
    else if (s == "history")
    {
        if (args.size() != 1)
        {
            cerr << "Wrong Command, Usage : nog history" << endl;
            return 1;
        }
        cout << "This is the history : " << endl;
    }
    else if (s == "format")
    {
        if (args.size() != 1)
        {
            cerr << "Wrong Command, Usage : nog format" << endl;
            return 1;
        }
        cout << "Available Formats are :  " << endl;
        cout << formatLines();
    }
    else if (s == "--version" || s == "-v")
    {
        if (args.size() != 1)
        {
            cerr << "Wrong Command, Usage : nog --version" << endl;
            return 1;
        }
        cout << "Nog Version : 1.0.0" << endl;
    }
    else
    {
        cerr << "Unknown Cmd : Type 'nog help' for help " << endl;
        return 1;
    }
    return 0;
}