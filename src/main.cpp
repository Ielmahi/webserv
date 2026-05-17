// =============================================================================
//  src/main.cpp
//  OWNER: [ostouayr]
//
//  Entry point. Parses argv, builds Config, runs EventLoop.
//  Subject IV.1: ./webserv [configuration file]
// =============================================================================

#include "Config.hpp"
#include "EventLoop.hpp"
#include <iostream>
#include <csignal>

static EventLoop* g_loop = 0;

static void handleSignal(int /*sig*/)
{
    if (g_loop)
        g_loop->stop();
}

// Default Config used until ConfigParser::parseFromFile() is finished.
// One server on 0.0.0.0:8080, one "/" location rooted at ./www.
static Config makeDefaultConfig()
{
    Config cfg;
    ServerConfig srv;
    srv.host                 = "0.0.0.0";
    srv.port                 = 8089;
    srv.client_max_body_size = 10 * 1024 * 1024;

    LocationConfig loc;
    loc.path        = "/";
    loc.root        = "./www";
    loc.index       = "index.html";
    loc.autoindex   = true;
    loc.upload_path = "./www/uploads";
    loc.methods.push_back("GET");
    loc.methods.push_back("POST");
    loc.methods.push_back("DELETE");
    srv.locations.push_back(loc);

    cfg.servers.push_back(srv);
    return cfg;
}

int main(int argc, char** argv)
{
    (void)argc;
    (void)argv;

    std::signal(SIGPIPE, SIG_IGN);

    Config cfg = makeDefaultConfig();
    EventLoop loop(cfg);
    g_loop = &loop;

    std::signal(SIGINT,  handleSignal);
    std::signal(SIGTERM, handleSignal);

    try {
        loop.setup();
        loop.run();
    } catch (const std::exception& e) {
        std::cerr << "webserv: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
