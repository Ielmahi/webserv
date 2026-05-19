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

int main(int argc, char** argv)
{
    if (argc != 2)
    {
        std::cerr << "Usage: " << argv[0] << " <config_file>" << std::endl;
        return 1;
    }

    std::signal(SIGPIPE, SIG_IGN);
    std::signal(SIGINT,  handleSignal);
    std::signal(SIGTERM, handleSignal);

    try
    {
        Config cfg = ConfigParser::parseFromFile(argv[1]);
        EventLoop loop(cfg);
        g_loop = &loop;
        loop.setup();
        loop.run();
    }
    catch (const std::exception& e)
    {
        std::cerr << "webserv: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
