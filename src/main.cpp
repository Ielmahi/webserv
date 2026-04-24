// =============================================================================
//  src/main.cpp
//  OWNER: [ostouayr]
//  PURPOSE: entry point.  Parse argv, load config, install signal handlers,
//           run EventLoop until a signal asks for shutdown.
// =============================================================================

#include "Common.hpp"
#include "Config.hpp"
#include "EventLoop.hpp"

#include <iostream>
#include <stdexcept>
#include <csignal>

// Shared by signal handler and main loop.  volatile because it is written
// from a signal handler.
static volatile bool g_keep_running = true;

extern "C" void onSignal(int sig) {
	(void)sig;
	g_keep_running = false;
}

static void installSignalHandlers() {
	std::signal(SIGINT,  onSignal);
	std::signal(SIGTERM, onSignal);
	// SIGPIPE can be raised when we write() to a socket the peer just closed.
	// We must NEVER check errno after write, and we must NOT crash on a
	// closed peer.  Ignoring SIGPIPE turns the error into EPIPE on the write,
	// which send() will report via its return value.
	std::signal(SIGPIPE, SIG_IGN);
}

int main(int argc, char** argv) {
	const char* cfg_path = (argc >= 2) ? argv[1] : "configs/default.conf";

	try {
		Config cfg = ConfigParser::parseFromFile(cfg_path);

		installSignalHandlers();

		EventLoop loop(cfg);
		loop.run(const_cast<bool*>(&g_keep_running));
	}
	catch (const std::exception& e) {
		std::cerr << "webserv: fatal: " << e.what() << std::endl;
		return 1;
	}

	std::cout << "webserv: shutting down cleanly" << std::endl;
	return 0;
}
