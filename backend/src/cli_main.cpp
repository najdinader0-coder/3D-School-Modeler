// schoolc.exe: compile a SchoolLang file from the command line.
//   schoolc <file.school>                         prints the full JSON response
//   schoolc <file.school> --python                prints only the generated Python code
//   schoolc <file.school> --python --out school.py   writes the Python code to a file
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "schoolc/automaton.hpp"
#include "schoolc/compiler.hpp"

static int usage() {
    std::cerr << "Usage: schoolc <file.school> [--python] [--out <file>]\n";
    return 2;
}

int main(int argc, char** argv) {
    if (argc < 2) return usage();

    bool pythonOnly = false;
    std::string outPath;
    for (int i = 2; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--python") {
            pythonOnly = true;
        } else if (arg == "--out" && i + 1 < argc) {
            outPath = argv[++i];
        } else {
            return usage();
        }
    }

    std::ifstream in(argv[1], std::ios::binary);
    if (!in) {
        std::cerr << "Cannot open file: " << argv[1] << "\n";
        return 2;
    }
    std::stringstream buffer;
    buffer << in.rdbuf();

    schoolc::AutomatonRegistry registry;
    schoolc::registerDefaultAutomata(registry);
    schoolc::json out = schoolc::compileSource(buffer.str(), registry);
    const bool ok = out["success"].get<bool>();

    if (pythonOnly && !ok) {
        // Never write error JSON into a .py file.
        std::cerr << out["errors"].dump(2) << "\n";
        return 1;
    }

    std::string text = pythonOnly
                           ? out["translation"]["code"].get<std::string>()
                           : out.dump(2, ' ', false, schoolc::json::error_handler_t::replace) + "\n";

    if (outPath.empty()) {
        std::cout << text;
    } else {
        std::ofstream file(outPath, std::ios::binary);
        if (!file) {
            std::cerr << "Cannot write file: " << outPath << "\n";
            return 2;
        }
        file << text;
    }
    return ok ? 0 : 1;
}