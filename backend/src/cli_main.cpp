#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "schoolc/automaton.hpp"
#include "schoolc/compiler.hpp"
int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: schoolc <file.school> [--python]\n";
        return 2;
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

    const bool pythonOnly = argc > 2 && std::string(argv[2]) == "--python";
    if (pythonOnly && out["success"].get<bool>()) {
        std::cout << out["translation"]["code"].get<std::string>();
    } else {
        std::cout << out.dump(2, ' ', false, schoolc::json::error_handler_t::replace) << "\n";
    }
    return out["success"].get<bool>() ? 0 : 1;
}