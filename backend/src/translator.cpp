#include "schoolc/translator.hpp"

namespace schoolc {

std::string generatePythonCode(const School& school) {
    return "from ursina import *\n# Placeholder translation for school " + school.name + "\n";
}

}  