*This project has been created as part of the 42 curriculum by ilelmahi, ostouayr, oachbani.*

# webserv

## Description

An HTTP/1.1 server written in C++98. It listens on configurable host:port pairs, parses requests, serves static files, accepts uploads, supports DELETE, runs CGI scripts, and stays non-blocking using a single `poll()` event loop. The configuration file format is inspired by NGINX's `server { ... }` block.

## Instructions

Build and run:

```sh
make
./webserv configs/default.conf
```

Then in a browser open `http://127.0.0.1:8080/`, or test with `telnet 127.0.0.1 8080` and type `GET / HTTP/1.0` followed by two blank lines.

`make clean` removes object files, `make fclean` also removes the binary, `make re` rebuilds from scratch.

## Module ownership

Every source file starts with an `OWNER: [<login>]` comment. Owners pick up the `TODO [<login>]:` markers inside their files.

| Module                                                | Owner       |
| ----------------------------------------------------- | ----------- |
| Config parser, sockets, poll loop, connection mgmt    | `ostouayr`  |
| HTTP parser, response serializer, MIME, chunked, multipart | `ilelmahi`  |
| Routing, static/upload/delete/autoindex, redirects, CGI    | `oachbani`  |

Shared contracts live in `includes/Common.hpp`, `Config.hpp`, `Request.hpp`, `Response.hpp` and require team agreement to change.

## Resources

- RFC 7230 (HTTP/1.1 message syntax) and RFC 7231 (semantics).
- RFC 3875 (CGI/1.1).
- NGINX docs for the `server` block configuration shape.
- Subject PDF (`webserv.pdf`) at the repo root.

## AI use

AI was used to brainstorm the module split, draft this skeleton (header declarations, empty `.cpp` stubs with TODO markers, Makefile, sample config, and HTML assets), and explain HTTP/CGI concepts during research. All implementation work behind the `TODO` markers is done by the team. Each owner reads, questions, and rewrites anything they cannot fully explain in their own words.
