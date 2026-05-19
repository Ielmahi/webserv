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

int main(int argc, char** argv) {
    // TODO [ostouayr]:
    //   1. Validate argc (1 or 2 args). Default config path if no arg.
    //   2. Config cfg = ConfigParser::parseFromFile(path);
    //   3. Install signal handlers: SIGINT, SIGTERM (graceful), SIGPIPE (ignore).
    //   4. EventLoop loop(cfg); loop.setup(); g_loop = &loop; loop.run();
    //   5. Wrap in try/catch so we never crash on std::exception.
    if (argc != 2)
    {
        std::cerr << "Invalid Arguments" << std::endl;
        return (1);
    }
    try
    {
        std::string path = argv[1];
        Config cfg = ConfigParser::parseFromFile(path);
        EventLoop loop(cfg);
        loop.setup();
        loop.run();
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }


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
