// compiler.hpp
#pragma once

#include <string>

#include "schoolc/automaton.hpp"
#include "schoolc/json_output.hpp"

namespace schoolc {


json compileSource(const std::string& source, const AutomatonRegistry& registry);

}  