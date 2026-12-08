#include <iostream>
#include <string>
#include <vector>
#include <filesystem>

using namespace std;
namespace fs = std::filesystem;

bool verbose = false;

// prints only when --verbose is used
void logv(const string &msg)
{
    if (verbose)
    {
        cout << "[verbose] " << msg << endl;
    }
}

int main(int argc, char *argv[])
{
    vector<string> args; // normal arguments, flags are kept out of this
    bool allowOverride = false;

    for (int i = 1; i < argc; i++) // separate the flags from the normal arguments
    {
        string a = argv[i];
        if (a == "--verbose")
        {
            verbose = true;
        }
        else if (a == "--override")
        {
            allowOverride = true;
        }
        else if (a.rfind("--", 0) == 0 && a != "--version") // starts with -- but we don't know it
        {
            cerr << "Unknown option : " << a << endl;
            return 1;
        }
        else
        {
            args.push_back(a);
        }
    }

    // from here we count args.size() instead of argc
    // args[0] = command, args[1] = first value, args[2] = second value
    if (args.empty())
    {
        cerr << "No arguments provided. Type 'nog help' for help." << endl;
        return 1;
    }

    string s = args[0];
    logv("Command : " + s);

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
        cout << " --verbose   Show extra details" << endl;
        cout << " --override  Replace the output file if it already exists" << endl;
    }
    else if (s == "convert")
    {
        if (args.size() != 3)
        {
            cerr << "Wrong Command, Usage : nog convert <from> <to> [--override]" << endl;
            return 1;
        }

        fs::path in = args[1];
        fs::path out = args[2];
        error_code ec; // so the checks never throw an error

        if (!fs::is_regular_file(in, ec)) // the input must be a real file
        {
            cerr << "Input file not found : " << in.string() << endl;
            return 1;
        }
        logv("Input file found : " + in.string());

        if (!out.has_parent_path()) // no folder given, so use the same folder as the input
        {
            out = in.parent_path() / out;
            logv("No output path given, using : " + out.string());
        }

        fs::path outDir = out.parent_path(); // the output folder has to exist
        if (!outDir.empty() && !fs::is_directory(outDir, ec))
        {
            cerr << "Output folder does not exist : " << outDir.string() << endl;
            return 1;
        }

        if (fs::exists(out, ec) && fs::equivalent(in, out, ec)) // never overwrite the input file itself
        {
            cerr << "Output file cannot be the same as the input file." << endl;
            return 1;
        }

        if (fs::exists(out, ec)) // output already there, needs --override to replace it
        {
            if (!allowOverride)
            {
                cerr << "Output file already exists : " << out.string() << endl;
                cerr << "Use --override to replace it." << endl;
                return 1;
            }
            logv("Output exists, --override given, it will be replaced");
        }

        cout << in.string() << " -> " << out.string() << endl; // real conversion comes later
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
        cout << " | Image Files : jpg ,png ,webp ,jpeg  " << endl;
        cout << " | Documents   : docx ,pdf " << endl;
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