*This project has been created as part of the 42 curriculum by ilelmahi, ostouayr, oachbani.*

# webserv

A small HTTP/1.1 server written from scratch in C++98, using a single
non-blocking `poll()` loop for all I/O.

## Description

`webserv` listens on one or more `host:port` pairs declared in a
configuration file, accepts TCP connections, parses HTTP/1.1 requests,
serves static files, handles file uploads and deletions, performs
URL redirections, and executes CGI scripts (PHP, Python).

The codebase is split across three authors, one per architectural layer:

| Author     | Layer                | Modules                                           |
|------------|----------------------|---------------------------------------------------|
| `ostouayr` | transport + config   | `src/main.cpp`, `src/config/`, `src/net/`         |
| `ilelmahi` | HTTP protocol        | `src/http/`                                       |
| `oachbani` | routing + CGI        | `src/app/`, `src/cgi/`                            |

Every source file carries an `OWNER: [...]` header comment so there is
no ambiguity about who maintains what.

## Instructions

### Build

```sh
make
```

Builds with `c++ -Wall -Wextra -Werror -std=c++98`.

### Run

```sh
./webserv                       # uses configs/default.conf
./webserv path/to/your.conf
```

### Test the current milestone (M1: echo)

```sh
telnet 127.0.0.1 8080
# type anything and press enter; the server echoes it back
# Ctrl-] then "quit" to exit telnet
```

### Development roadmap

The project is developed in five milestones.  At each milestone the
server still builds, still runs, and exposes strictly more features
than the previous one.

- **M1 (current): echo server.** Proves socket + `poll()` + non-blocking I/O.
- **M2: Hello World HTTP.** `Connection::onPollIn` calls `RequestParser`
  and `ResponseSerializer` instead of echoing.
- **M3: static site.** Real config parser, `Router`, `StaticHandler`,
  `MimeTypes`.
- **M4: full HTTP.** POST uploads, DELETE, redirects, autoindex,
  chunked encoding, multipart, `client_max_body_size`, per-client
  timeouts.
- **M5: CGI.** `CgiSession` fully wired into the `poll()` loop.

## Resources

- **RFC 7230**: HTTP/1.1 Message Syntax and Routing.
- **RFC 7231**: HTTP/1.1 Semantics and Content.
- **RFC 7578**: Returning Values from Forms: multipart/form-data.
- **RFC 3875**: The Common Gateway Interface (CGI) Version 1.1.
- **NGINX docs**: [`server` block reference](https://nginx.org/en/docs/http/ngx_http_core_module.html)
  for configuration file inspiration.
- **`man 2 poll`, `man 2 socket`, `man 2 fork`, `man 2 execve`.**
- **Beej's Guide to Network Programming** (background reading for sockets).

### AI usage

AI tooling was used only for the initial architectural scaffolding:
deciding the three-module split (transport / protocol / application),
drafting the empty file tree, writing the `OWNER` header comments, and
producing milestone documentation.  Every implementation — the real
parser, the router, the CGI executor, and so on — is written and
reviewed by the three authors themselves.  Each author can explain
every line of code they ship, and any file whose owner cannot defend
it line-by-line is rewritten before evaluation.
