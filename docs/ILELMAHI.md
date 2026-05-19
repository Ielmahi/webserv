# Ilelmahi's part — Webserv eval cheat sheet

> The whole HTTP layer: **wire bytes ↔ structured request/response**.
> Network (`ostouayr`) gives me bytes, I produce a `Request`. Router
> (`oachbani`) hands me a `Response`, I produce bytes back.

---

## 0. Big picture — where my code sits

```
              CLIENT  (browser, curl)
                 │
                 │ raw HTTP/1.1 bytes
                 ▼
     ┌───────────────────────────────────┐
     │   ostouayr: socket + poll + recv  │
     └─────────────┬─────────────────────┘
                   │ char buf[4096]
                   ▼
     ┌───────────────────────────────────┐    ┌──────────────────┐
     │  ilelmahi: RequestParser          │───▶│  ChunkedDecoder  │ (mine)
     │  feedBytes(buf, n) → ParseResult  │    └──────────────────┘
     └─────────────┬─────────────────────┘
                   │ Request (struct)
                   ▼
     ┌───────────────────────────────────┐    ┌──────────────────┐
     │  oachbani: Router + handlers      │───▶│ MultipartParser  │ (mine)
     └─────────────┬─────────────────────┘    └──────────────────┘
                   │ Response (struct)
                   ▼
     ┌───────────────────────────────────┐
     │  ilelmahi: ResponseSerializer     │
     │  serialize(resp) → vector<char>   │
     └─────────────┬─────────────────────┘
                   │ raw bytes
                   ▼
     ┌───────────────────────────────────┐
     │   ostouayr: send() loop           │
     └─────────────┬─────────────────────┘
                   │
                   ▼
                 CLIENT
```

**One sentence for the evaluator:**
*"My part is the HTTP layer. I turn raw TCP bytes into a parsed Request
the router can use, and I turn the Response the router returns back into
HTTP/1.1 wire bytes. I also own the helpers — chunked decoding, multipart
parsing, MIME type lookup, and error page generation."*

**My files (all in `src/http/` and `includes/`):**

| File | Role |
|------|------|
| `Request.hpp/cpp` | The parsed-request struct + helpers |
| `RequestParser.hpp/cpp` | **bytes → Request** (main state machine) |
| `ChunkedDecoder.hpp/cpp` | Sub-state machine for `Transfer-Encoding: chunked` |
| `MultipartParser.hpp/cpp` | Parses `multipart/form-data` (file uploads) |
| `Response.hpp/cpp` | The response struct + helpers |
| `ResponseSerializer.cpp` | **Response → bytes** |
| `ErrorPages.hpp/cpp` | code → status message ("404" → "Not Found") |
| `MimeTypes.hpp/cpp` | extension → MIME type (".png" → "image/png") |

---

## 1. `Request` — the parsed request struct

**What:** The data shape that everyone downstream of me consumes.

```cpp
struct Request {
    std::string method_str;     // "GET"
    HttpMethod  method;          // METHOD_GET enum
    std::string uri;             // "/a/b?x=1"
    std::string path;            // "/a/b"   (no query)
    std::string query;           // "x=1"
    std::string version;         // "HTTP/1.1"
    std::map<std::string, std::string> headers;  // KEYS LOWERCASED
    std::vector<char>                  body;     // raw bytes
};
```

**Key design choices:**
- **Headers stored lowercase** → case-insensitive lookup is just `find(lower(name))`. HTTP is case-insensitive for header names (`Host:` == `host:`), so we normalize on insert.
- **`body` is `vector<char>`, not `string`** → bodies can contain `\0` bytes (uploaded binaries, images). `string` would still work but `vector<char>` makes intent explicit.
- **`path` and `query` split** → router only routes by `path`, CGI receives `query` via `QUERY_STRING`.

**Helpers:**
- `getHeader("Host")` — case-insensitive, returns `""` if absent.
- `hasBody()` — true iff `Content-Length > 0` OR `Transfer-Encoding: chunked`.
- `reset()` — clear all fields, called between requests on a keep-alive connection.

---

## 2. `RequestParser` — the heart of my part

**What:** A stateful machine that's fed bytes by the read loop and produces
a `Request` when the full message has arrived.

**Why stateful?** TCP gives you arbitrary chunks. One `recv()` might return
half a header. The next might return three full requests. The parser must
**resume from exactly where it left off**.

### 2.1 Public API (3 things to remember)

```cpp
ParseResult feedBytes(const char* buf, size_t n);
                       // returns one of:
                       //   PARSE_INCOMPLETE → need more bytes
                       //   PARSE_COMPLETE   → request ready
                       //   PARSE_ERROR      → malformed, see errorReason()

const Request&     getRequest()   const;  // valid only after COMPLETE
const std::string& errorReason()  const;  // e.g. "400 Bad Request: ..."
void               reset();               // prepare for next request (keep-alive)
```

### 2.2 The state machine

```
                 ┌─────────────────────────┐
   feedBytes ───▶│   ST_REQUEST_LINE       │  waiting for "GET / HTTP/1.1\r\n"
                 └────────────┬────────────┘
                              │ line consumed, parseRequestLine() ok
                              ▼
                 ┌─────────────────────────┐
                 │   ST_HEADERS            │  reading "Key: value\r\n" lines
                 │                         │  until blank line ("\r\n\r\n")
                 └────────────┬────────────┘
                              │ blank line found, inspect headers:
                              │
              ┌───────────────┼───────────────┐
              │               │               │
              ▼               ▼               ▼
   Transfer-Encoding:  Content-Length     neither
       chunked            > 0           (no body)
              │               │               │
              ▼               ▼               ▼
   ┌──────────────────┐ ┌──────────────────┐ ┌──────────┐
   │ ST_BODY_CHUNKED  │ │ ST_BODY_CONTENT_ │ │ ST_DONE  │
   │ delegates to     │ │      LENGTH      │ └──────────┘
   │ ChunkedDecoder   │ │ read exactly N b │      │
   └────────┬─────────┘ └────────┬─────────┘      │
            │                    │                │
            └──────────┬─────────┘                │
                       ▼                          │
                  ┌──────────┐                    │
                  │ ST_DONE  │◀───────────────────┘
                  └──────────┘   PARSE_COMPLETE

   any malformed input → ST_ERROR → PARSE_ERROR
```

### 2.3 The 4 active states in plain English

| State | What it reads | When it leaves |
|-------|---------------|----------------|
| `ST_REQUEST_LINE` | One line `METHOD URI HTTP/x.y\r\n` | When `\r\n` found and 3 valid tokens |
| `ST_HEADERS` | One `Key: value\r\n` line at a time | When **empty** line `\r\n` arrives (end-of-headers) |
| `ST_BODY_CONTENT_LENGTH` | Bulk-copies up to N bytes into body | When `bytes_expected` hits 0 |
| `ST_BODY_CHUNKED` | Hands bytes to `ChunkedDecoder` | When decoder reports `CHUNK_DONE` |

### 2.4 The progress loop (the trick of the file)

```cpp
bool progress = true;
while (progress) {
    progress = false;
    // ... if a state was able to advance, set progress = true
}
return PARSE_INCOMPLETE;
```

**Why?** One call to `feedBytes` might receive enough bytes to finish the
request line **and** all headers **and** part of the body. The loop keeps
running until no state can make progress (i.e. we ran out of bytes for the
current state). Without this loop, we'd return `PARSE_INCOMPLETE` after each
state and waste a `recv()` round-trip.

### 2.5 Request-line parsing rules

A request line must be exactly: `METHOD<space>URI<space>VERSION\r\n`

I reject:
- Missing first space → `400 missing space in request line`
- Missing second space → `400 missing second space`
- A **third** space (extra tokens) → `400 extra spaces`
- Method that isn't `GET` / `POST` / `DELETE` → `501 Not Implemented`
- URI not starting with `/` → `400 URI must start with '/'`
- Version not `HTTP/1.0` or `HTTP/1.1` → `505 HTTP Version Not Supported`

Then I split `uri` on `?` to produce `path` and `query`.

### 2.6 Header-line parsing rules

Each header line: `Key:<optional space>value\r\n`

I reject:
- No colon at all → `400 header line missing colon`
- Colon at position 0 (empty name) → `400 empty header name`
- **Whitespace before the colon** → `400 whitespace before ':' in header`
  (RFC 7230 §3.2.4 — important for "smuggling" defense)

I trim leading/trailing whitespace from the value, then **lowercase the key**
before inserting. Duplicate keys just overwrite.

### 2.7 Body handling

- **`Content-Length: N`** — bulk-copy `min(buffer.size(), bytes_expected)`
  bytes into `_req.body`, repeat until `bytes_expected == 0`. Constant time
  per call, no per-byte loop.
- **`Transfer-Encoding: chunked`** — forward the whole buffer to
  `ChunkedDecoder`; it appends decoded bytes to `_req.body` and reports back.
- **Neither header** — request has no body, `ST_DONE` immediately.
- **`Content-Length: 0`** — same as no body.
- **`Content-Length: -3`** — `400`.

### 2.8 Likely eval questions on RequestParser

> **Q: What happens if `recv()` returns only `"GET / HT"`?**
> A: The state stays in `ST_REQUEST_LINE`, the bytes are appended to
> `_buffer`, `feedBytes` returns `PARSE_INCOMPLETE`. Next `recv()` will
> bring more bytes, we look for `\r\n`, find it, and proceed.

> **Q: What happens if the client never sends `\r\n\r\n`?**
> A: We stay in `ST_HEADERS` forever, returning `PARSE_INCOMPLETE` each
> call. `ostouayr`'s timeout (60s) closes the connection. (We don't enforce
> a max header size here, but adding one would be a one-line check.)

> **Q: Why lowercase header keys?**
> A: HTTP header names are case-insensitive. Normalizing on insert makes
> every lookup O(log n) without an `equal_range` dance.

> **Q: How does keep-alive reset work?**
> A: After the response is sent, `Connection` calls `parser->reset()`,
> which clears `_state` back to `ST_REQUEST_LINE` and zeroes the buffers.
> The same parser instance handles the next request.

> **Q: Where does the 400/501/505 status come from?**
> A: `parseRequestLine`/`parseHeaderLine` set `_error_reason` like
> `"400 Bad Request: ..."`. In `EventLoop::onPollIn` I extract the leading
> integer with `statusFromReason()` and pass it to `buildErrorResponse`.

---

## 3. `ChunkedDecoder` — the chunked body sub-state machine

**What:** Decode HTTP/1.1 chunked transfer encoding. Used only inside
`ST_BODY_CHUNKED`.

**What chunked looks like on the wire:**

```
5\r\n              ← size in hex
Hello\r\n          ← exactly 5 bytes, then CRLF
6\r\n              ← next chunk
 World\r\n
0\r\n              ← zero-size = end marker
\r\n               ← (optional trailer headers, then blank line)
```

### 3.1 The state machine

```
                ┌────────────────────────────┐
   feed() ─────▶│      ST_SIZE_LINE          │  accumulate hex digits
                │  (read "<hex>;ext...\r\n") │  until \r\n
                └──────────────┬─────────────┘
                               │
                ┌──────────────┴──────────────┐
                │                             │
       size == 0│                             │size > 0
                ▼                             ▼
        ┌────────────┐                ┌────────────────┐
        │ ST_TRAILER │                │ ST_CHUNK_DATA  │  bulk copy
        │ skip until │                │ (read `size`   │  exactly `size`
        │  blank line│                │  bytes)        │  bytes
        └─────┬──────┘                └────────┬───────┘
              │ blank line                     │ done
              ▼                                ▼
        ┌────────────┐                 ┌────────────────┐
        │  ST_DONE   │                 │ ST_CHUNK_CRLF  │  expect "\r\n"
        │ CHUNK_DONE │                 └────────┬───────┘
        └────────────┘                          │ ok
                                                ▼
                                          (back to ST_SIZE_LINE)

      malformed → ST_ERROR → CHUNK_ERROR
```

### 3.2 Key details for the eval

- **`_size_line` is reused** as a generic line accumulator for both the size
  line and the CRLF check and the trailer — one buffer, three uses.
- **Chunk extensions** (`5; foo=bar\r\n`) are silently stripped: I find `;`
  and erase from there.
- **Hex parsing** accepts `0-9`, `a-f`, `A-F`; anything else → `CHUNK_ERROR`.
- **Overflow check**: `if (size > (SIZE_MAX - d) / 16)` before each digit so
  we never wrap around on a malicious 64-bit size.
- **Bulk copy** in `ST_CHUNK_DATA`: one `insert(out.end(), buf+i, buf+i+take)`
  per call — no per-byte loop for the payload.
- **Trailer** is read but **dropped**. We don't promote trailer fields into
  request headers.

### 3.3 Likely eval questions

> **Q: What is "chunked encoding" for?**
> A: When the client doesn't know the body size in advance (streaming a
> generated file, CGI output), it sends chunks instead of one big body
> with `Content-Length`.

> **Q: Why a separate class, not a 5th state in `RequestParser`?**
> A: Cohesion. Chunked has its own 6 states. Mixing it into RequestParser
> would mean 10 states in one switch. The separation also lets me unit-test
> chunked decoding in isolation.

> **Q: What if a chunk's CRLF is split across two `recv()` calls?**
> A: `ST_CHUNK_CRLF` reads **one byte at a time**, checks that byte 1 is
> `\r` and byte 2 is `\n`, then transitions. So splitting `\r\n` across
> calls just means we leave `ST_CHUNK_CRLF` with one byte consumed and
> resume when more arrive.

---

## 4. `MultipartParser` — file upload body parser

**What:** Parses `multipart/form-data` bodies (browser file uploads).
Stateless utility: feed it a complete body + the boundary string, get
back a vector of parts.

### 4.1 What multipart/form-data looks like

```
Content-Type: multipart/form-data; boundary=----WebKitFormBoundaryABC

------WebKitFormBoundaryABC\r\n
Content-Disposition: form-data; name="username"\r\n
\r\n
ilias\r\n
------WebKitFormBoundaryABC\r\n
Content-Disposition: form-data; name="file"; filename="cat.png"\r\n
Content-Type: image/png\r\n
\r\n
<RAW BINARY BYTES OF cat.png>\r\n
------WebKitFormBoundaryABC--\r\n      ← "--" suffix = last part
```

### 4.2 The flow

```
   parse(body, boundary, out):
        │
        ▼
   ┌──────────────────────────────────────┐
   │ scan for first "--<boundary>"        │  → returns false if absent
   └──────────────┬───────────────────────┘
                  │
                  ▼
   ┌──────────────────────────────────────┐
   │  LOOP:                                │
   │   1. is next byte "--"? → DONE (last part)
   │   2. consume "\r\n"                   │
   │   3. read headers until "\r\n\r\n"    │
   │   4. extract name/filename/c-type     │
   │   5. find next "\r\n--<boundary>"     │
   │   6. body = bytes between them        │
   │   7. push_back(part), loop            │
   └──────────────────────────────────────┘
```

### 4.3 Two helpers worth memorizing

**`findBytes(haystack, hay_len, needle, needle_len)`**
A `memmem`-style scan using `memcmp`. **Binary-safe** — works on bodies
containing `\0`. I can't use `strstr` because uploaded files contain null
bytes that would terminate the C string early.

**`extractParam(s, "name")`**
Looks for `name=...` but only if `name=` is a **standalone token** —
preceded by start-of-string, `;`, space, or tab. Without this guard, asking
for `name` would match inside `filename="..."` and return the filename. The
guard was the bug-fix moment of writing this file.

### 4.4 `extractBoundary` for the Content-Type header

```
Content-Type: multipart/form-data; boundary="--xyz"   → "--xyz"
Content-Type: multipart/form-data; boundary=--xyz     → "--xyz"
```

Case-insensitive on `boundary=`, value can be quoted or terminate at `;`/EOS.

### 4.5 Likely eval questions

> **Q: Why is `MultipartParser` stateless while `RequestParser` is stateful?**
> A: `RequestParser` is fed bytes incrementally from `recv()`. By the time
> we know it's a multipart upload, `RequestParser` has already accumulated
> the full body in `request.body`. So multipart parses a complete buffer
> all at once — no need for resumption.

> **Q: What if the body is huge?**
> A: We currently load the whole body into RAM (RFC's allowed). The
> `client_max_body_size` config rejects too-big uploads before they ever
> reach the parser.

> **Q: How do you tell a "file" part from a "regular form field" part?**
> A: `filename` is non-empty → it's a file → write `body` to disk. Empty
> filename → regular form field (text input).

---

## 5. `Response` + `ResponseSerializer` — the way back

### 5.1 The Response struct

```cpp
struct Response {
    int                                status_code;     // 200
    std::string                        status_message;  // "OK"
    std::map<std::string, std::string> headers;
    std::vector<char>                  body;
};
```

Helpers:
- `setStatus(404)` — sets code **and** auto-fills `status_message` via `ErrorPages`.
- `setHeader("Content-Type", "text/html")` — straight overwrite.
- `setBodyFromString("<html>...</html>")` — bytes copy.
- `reset()` — defaults to 200 OK with empty body.

### 5.2 ResponseSerializer — Response → bytes

The exact inverse of RequestParser. **Much simpler**, because there's no
state, no partial input — we have a complete Response and write a complete
buffer.

```
   serialize(resp):
        │
        ▼
   ┌───────────────────────────────────────────────────┐
   │ "HTTP/1.1 <code> <message>\r\n"                   │ ← status line
   │ "Content-Length: <body.size()>\r\n"  (if missing) │ ← auto-add
   │ "Connection: close\r\n"              (if missing) │ ← auto-add
   │ "<Key>: <value>\r\n"  for every header            │
   │ "\r\n"                                            │ ← blank line
   │ <body bytes>                                      │ ← body
   └───────────────────────────────────────────────────┘
        │
        ▼
   std::vector<char>  →  ostouayr's send_buf
```

**Two auto-adds:**
- `Content-Length` — only if the handler didn't already set it. This
  guarantees the client knows when the response ends.
- `Connection: close` — same logic. We don't support keep-alive properly
  yet, so close is the safe default. (The parser **does** support keep-alive
  via `reset()`, but the loop currently always closes.)

### 5.3 `buildErrorResponse(code, error_pages)`

Used everywhere we need to send `400 Bad Request`, `404 Not Found`, etc.

```
   buildErrorResponse(404, error_pages):
        │
        ▼
   ┌──────────────────────────────────────┐
   │  is there a custom page in config?   │
   │   error_pages[404] = "/www/404.html" │
   └──────────────┬───────────────────────┘
                  │
        yes ──────┴────── no
        │                  │
        ▼                  ▼
   open it,           ErrorPages::defaultBody(404)
   read into body     "<html><body><h1>404 Not Found</h1>..."
        │                  │
        └──────────┬───────┘
                   ▼
              Response{ 404, "Not Found", body, ... }
```

### 5.4 Likely eval questions

> **Q: Where does the `200 OK` text come from?**
> A: `setStatus(200)` calls `ErrorPages::messageFor(200)` which has a
> switch statement: `case 200: return "OK"`. There's one source of truth.

> **Q: What if the handler forgets to set Content-Length?**
> A: `serialize()` adds it automatically from `body.size()`. So handlers
> can just fill `body` and forget the header.

> **Q: What if the body contains binary?**
> A: `vector<char>` is binary-safe. We never do anything like `strlen` on
> the body. The status line + headers are ASCII so building them with
> `ostringstream` is fine.

> **Q: Why is `Connection: close` hardcoded?**
> A: To stay simple. The parser supports keep-alive (it has `reset()`),
> but the event loop currently closes after each response. Switching to
> persistent connections would mean: not removing the connection on
> `onPollOut` completion, calling `parser->reset()` and `response.reset()`
> instead, and only adding `Connection: close` when we actually intend to.

---

## 6. `ErrorPages` — status code → human text

```cpp
ErrorPages::messageFor(404)       → "Not Found"
ErrorPages::defaultBody(404)      → "<html><body><h1>404 Not Found</h1>..."
```

One switch statement, every status code we use. **Why a class?** Single
source of truth — `setStatus()`, `buildErrorResponse()`, and any handler
that wants the canonical message all call the same function. Add `301
Moved Permanently` once, every caller picks it up.

Covered codes: `200 201 204 301 302 400 403 404 405 408 413 500 501 505`.
Anything else → `"Unknown"`.

---

## 7. `MimeTypes` — extension → MIME type

```cpp
MimeTypes::fromPath("/www/index.html")  → "text/html"
MimeTypes::fromPath("/www/photo.JPG")   → "image/jpeg"
MimeTypes::fromPath("/www/Makefile")    → "application/octet-stream"
```

Strategy:
1. Find last `.` in the path.
2. If the dot is **before** the last `/` (e.g. `/foo.bar/baz`), no extension.
3. Lowercase the extension.
4. Look up in a static `map` (built once on first call).
5. Unknown → `application/octet-stream`.

Table covers: html, htm, css, js, json, png, jpg/jpeg, gif, svg, ico, txt, pdf.

---

## 8. The flow end-to-end — what happens for `curl /index.html`

```
1. Client opens TCP, sends:
       GET /index.html HTTP/1.1\r\n
       Host: localhost\r\n
       \r\n

2. ostouayr's poll wakes up on POLLIN.
   ClientHandler::onPollIn(fd) reads 4096 bytes.

3. parser.feedBytes(buf, n):
       ST_REQUEST_LINE → finds \r\n → parseRequestLine
            → method=GET, path="/index.html", version=HTTP/1.1
       ST_HEADERS     → "Host: localhost" → headers["host"]="localhost"
       ST_HEADERS     → blank line, no CL, no TE → ST_DONE
   returns PARSE_COMPLETE.

4. Router (oachbani):
       match location "/" → root="./www"
       fs_path = "./www/index.html"
       handleStaticFile → reads file → resp{200, body=<html>}

5. ResponseSerializer::serialize(resp):
       "HTTP/1.1 200 OK\r\n"
       "Content-Length: 1234\r\n"
       "Connection: close\r\n"
       "Content-Type: text/html\r\n"
       "\r\n"
       <html bytes>

6. ostouayr's poll wakes up on POLLOUT.
   send() drains send_buf, then removeConnection(fd).
```

**My responsibilities in that flow: step 3 and step 5.**

---

## 9. Confused-on-stage cheat sheet — 5 things to memorize

If you blank, say these. Slowly. They cover ~80% of the questions.

1. **"My part is HTTP framing — wire bytes ↔ structured request/response.
   The network team gives me bytes, I give them a Request. The routing team
   gives me a Response, I give the network team bytes."**

2. **"`RequestParser` is a state machine because TCP gives you arbitrary
   byte chunks. It has 4 active states: request line, headers, body by
   Content-Length, body by chunked encoding. The parser persists across
   `recv()` calls so it resumes exactly where it left off."**

3. **"`ChunkedDecoder` is its own class because chunked encoding has its
   own 6 states — size line, chunk data, CRLF, trailer, done, error.
   Mixing it into the main parser would be 10+ states in one switch."**

4. **"`MultipartParser` is stateless because by the time we know it's a
   multipart upload, the whole body is already in RAM in `request.body`.
   No need for streaming."**

5. **"`ResponseSerializer` is the inverse of `RequestParser`. Status line
   + headers + blank line + body, in that order. It auto-adds
   `Content-Length` and `Connection: close` if the handler forgot them."**

---

## 10. Common follow-up questions across the whole part

> **Q: Where do you handle the `Host` header for virtual hosts?**
> A: Not in my part — I just store all headers in `request.headers`. The
> connection / router code reads `request.getHeader("Host")` to pick the
> right `ServerConfig`. My job is to make sure it's *parsed*, not to use it.

> **Q: Can two requests come in the same `recv()` buffer?**
> A: Yes (HTTP pipelining). My parser would consume the first request,
> return `PARSE_COMPLETE`, and the remaining bytes would still be in
> `_buffer`. After `reset()`, the next `feedBytes(NULL, 0)` would drain
> them. (We don't currently implement pipelining in the event loop, but
> the parser is ready for it.)

> **Q: What's the difference between `path` and `uri`?**
> A: `uri` is the raw thing after the method — `/a?x=1`. `path` is `/a`
> (no query). Router only uses `path`; CGI gets `query` as `QUERY_STRING`.

> **Q: Why no URL-decoding?**
> A: The router and handlers do it where needed. The parser keeps the URI
> as-is so we don't lose information (e.g. `%2F` vs `/` matter for some
> apps). Decoding is a presentation concern, not a parsing concern.

> **Q: What about HTTP/2?**
> A: Out of scope — the subject says HTTP/1.1 only. We reject everything
> except `HTTP/1.0` and `HTTP/1.1` with `505 HTTP Version Not Supported`.
