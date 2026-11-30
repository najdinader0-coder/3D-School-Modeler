// schoolc_server.exe: the HTTP server of API_CONTRACT.md (http://localhost:8080).
//   schoolc_server [port]
#include <httplib.h>

#include <cstdlib>
#include <exception>
#include <iostream>

#include "schoolc/api.hpp"

namespace {


bool originAllowed(const std::string& origin) {
    return origin == "http://localhost:5173" || origin == "http://127.0.0.1:5173";
}

void send(httplib::Response& res, const schoolc::ApiResponse& r) {
    res.status = r.status;
    if (!r.body.empty()) res.set_content(r.body, "application/json; charset=utf-8");
}

void sendError(httplib::Response& res, int status, const char* message) {
    res.status = status;
    res.set_content(std::string("{\"error\":\"") + message + "\"}", "application/json; charset=utf-8");
}

}  

int main(int argc, char** argv) {
    int port = 8080;
    if (argc > 1) port = std::atoi(argv[1]);
    if (port <= 0 || port > 65535) {
        std::cerr << "Usage: schoolc_server [port]\n";
        return 2;
    }

    schoolc::Api api;
    httplib::Server server;
    server.set_payload_max_length(1024 * 1024);  // 1 MB

   
    server.set_pre_routing_handler(
        [](const httplib::Request& req, httplib::Response& res) {
            const std::string origin = req.get_header_value("Origin");
            if (originAllowed(origin)) {
                res.set_header("Access-Control-Allow-Origin", origin);
                res.set_header("Vary", "Origin");
                res.set_header("Access-Control-Allow-Methods", "GET, POST, DELETE, OPTIONS");
                res.set_header("Access-Control-Allow-Headers", "Content-Type");
                res.set_header("Access-Control-Max-Age", "600");
            }
            if (req.method == "OPTIONS") {
                res.status = 204;
                return httplib::Server::HandlerResponse::Handled;
            }
            return httplib::Server::HandlerResponse::Unhandled;
        });

    server.Post("/api/compile", [&](const httplib::Request& req, httplib::Response& res) {
        send(res, api.compile(req.body));
    });
    server.Get("/api/automata", [&](const httplib::Request&, httplib::Response& res) {
        send(res, api.listAutomata());
    });
    server.Get(R"(/api/automata/([^/]+))", [&](const httplib::Request& req, httplib::Response& res) {
        send(res, api.getAutomaton(req.matches[1]));
    });
    server.Post("/api/automata", [&](const httplib::Request& req, httplib::Response& res) {
        send(res, api.addAutomaton(req.body));
    });
    server.Delete(R"(/api/automata/([^/]+))", [&](const httplib::Request& req, httplib::Response& res) {
        send(res, api.deleteAutomaton(req.matches[1]));
    });


    server.set_exception_handler(
        [](const httplib::Request&, httplib::Response& res, std::exception_ptr) {
            sendError(res, 500, "Internal server error.");
        });
    server.set_error_handler([](const httplib::Request&, httplib::Response& res) {
        if (!res.body.empty()) return;
        sendError(res, res.status, res.status == 404 ? "Not found." : "Request failed.");
    });

    std::cout << "SchoolLang compiler API listening on http://localhost:" << port
              << "  (Ctrl+C to stop)\n";
    if (!server.listen("127.0.0.1", port)) {
        std::cerr << "Could not start the server on port " << port
                  << " (is it already in use?).\n";
        return 1;
    }
    return 0;
}