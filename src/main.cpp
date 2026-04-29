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

    Config cfg;
    EventLoop loop(cfg);
    loop.setup();
    loop.run();


    // int socketFd = socket(AF_INET, SOCK_STREAM, 0);
    // struct sockaddr_in addr;

    // addr.sin_family = AF_INET; // it mean this adress as ipv4
    // addr.sin_addr.s_addr = INADDR_ANY; // socket lisening to all ips in this interface;
    // addr.sin_port = htons(8080);
    // bind(socketFd, (struct sockaddr *)&addr, sizeof(addr));
    // listen(socketFd, 10);
    // std::cout << "Listening on port 8080..." << std::endl;
    // // char buffer[1024];
    // // int bytes;
    // while (true)
    // {
    //     int clientfd = accept(socketFd, NULL, NULL);
    //     std::string response = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: 17\r\n\r\nLwebserver hhhhhh";
    //     send(clientfd, response.c_str(), response.length(), 0);
    // }
    (void)argc;
    (void)argv;
    (void)g_loop;
    (void)handleSignal;
    return 0;
}
