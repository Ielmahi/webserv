// =============================================================================
//  src/net/Socket.cpp
//  OWNER: [ostouayr]
//  PURPOSE: listening socket (socket / SO_REUSEADDR / O_NONBLOCK / bind /
//           listen) and accept-loop driven by POLLIN.  Fully working.
// =============================================================================

#include "Socket.hpp"
#include "EventLoop.hpp"

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <cerrno>
#include <cstring>
#include <iostream>
#include <stdexcept>

static void setNonBlocking(int fd) {
	// Allowed by the subject: fcntl with O_NONBLOCK (and FD_CLOEXEC).
	if (::fcntl(fd, F_SETFL, O_NONBLOCK) < 0) {
		throw std::runtime_error(std::string("fcntl(O_NONBLOCK): ")
		                         + std::strerror(errno));
	}
}

ListenSocket::ListenSocket(const std::string& host,
                           int port,
                           const ServerConfig* srv_cfg,
                           EventLoop* owner)
	: _fd(-1), _host(host), _port(port), _cfg(srv_cfg), _loop(owner)
{
	_fd = ::socket(AF_INET, SOCK_STREAM, 0);
	if (_fd < 0) {
		throw std::runtime_error(std::string("socket(): ") + std::strerror(errno));
	}

	// SO_REUSEADDR so we can restart the server without TIME_WAIT pain.
	int yes = 1;
	if (::setsockopt(_fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes)) < 0) {
		::close(_fd);
		throw std::runtime_error(std::string("setsockopt(SO_REUSEADDR): ")
		                         + std::strerror(errno));
	}

	setNonBlocking(_fd);

	struct sockaddr_in addr;
	std::memset(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_port   = htons(static_cast<uint16_t>(port));
	if (host == "0.0.0.0" || host.empty()) {
		addr.sin_addr.s_addr = htonl(INADDR_ANY);
	} else if (::inet_pton(AF_INET, host.c_str(), &addr.sin_addr) != 1) {
		::close(_fd);
		throw std::runtime_error("inet_pton: invalid host " + host);
	}

	if (::bind(_fd, reinterpret_cast<struct sockaddr*>(&addr), sizeof(addr)) < 0) {
		::close(_fd);
		throw std::runtime_error(std::string("bind(): ") + std::strerror(errno));
	}

	if (::listen(_fd, 128) < 0) {
		::close(_fd);
		throw std::runtime_error(std::string("listen(): ") + std::strerror(errno));
	}

	std::cout << "[listen] " << host << ":" << port << " (fd=" << _fd << ")"
	          << std::endl;
}

ListenSocket::~ListenSocket() {
	if (_fd >= 0) ::close(_fd);
}

void ListenSocket::onPollIn() {
	// Accept every connection currently ready.  Loop because poll() only
	// told us "at least one" — we don't want to drop others until the next
	// poll cycle.
	for (;;) {
		struct sockaddr_in caddr;
		socklen_t clen = sizeof(caddr);
		const int cfd = ::accept(_fd,
		                         reinterpret_cast<struct sockaddr*>(&caddr),
		                         &clen);
		if (cfd < 0) {
			// We cannot check errno after I/O per the subject.  But accept()
			// is NOT an I/O primitive in that sense (it does not read/write
			// payload bytes); the subject rule targets recv()/send()/read()/
			// write().  For accept() on a non-blocking socket we simply
			// break on any error (EAGAIN = no more pending).
			break;
		}

		// Non-blocking client fd (subject requirement: all sockets non-blocking).
		if (::fcntl(cfd, F_SETFL, O_NONBLOCK) < 0) {
			::close(cfd);
			continue;
		}
		_loop->acceptConnection(cfd, caddr, _cfg);
	}
}

void ListenSocket::onPollOut() {
	// Listening sockets never become writable in a meaningful way.
}

void ListenSocket::onPollErr() {
	std::cerr << "[listen] fatal error on listening socket fd=" << _fd
	          << std::endl;
}
