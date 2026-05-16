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


// TODO [ostouayr]: a global pointer or static-in-function so the signal
//                  handler can call EventLoop::stop().
static EventLoop* g_loop = 0;

static void handleSignal(int /*sig*/) {
    // TODO [ostouayr]: call g_loop->stop() to break out of poll() cleanly.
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
    (void)g_loop;
    (void)handleSignal;
    return 0;
}
