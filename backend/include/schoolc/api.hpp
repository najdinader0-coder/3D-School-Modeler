// api.hpp
// The logic of every HTTP endpoint of API_CONTRACT.md, independent of the network
// layer: each method takes the request body and returns a status code and a JSON body.
// The server (server_main.cpp) only connects URLs to these methods.
#pragma once

#include <mutex>
#include <string>

#include "schoolc/automaton.hpp"

namespace schoolc {

struct ApiResponse {
    int status;
    std::string body; 
};

class Api {
public:
    Api();  

    ApiResponse compile(const std::string& requestBody);            // POST /api/compile
    ApiResponse listAutomata();                                     // GET /api/automata
    ApiResponse getAutomaton(const std::string& id);                // GET /api/automata/{id}
    ApiResponse addAutomaton(const std::string& requestBody);       // POST /api/automata
    ApiResponse deleteAutomaton(const std::string& id);             // DELETE /api/automata/{id}

private:
    std::mutex mutex_;  
    AutomatonRegistry registry_;
};

}  