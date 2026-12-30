# ⚡ AetherNet

AetherNet is a lightweight, event-driven HTTP/1.1 web server written in modern C++17 with zero external runtime dependencies. It pairs Linux `epoll` multiplexing with a multi-threaded worker pool, HTTP validation, path-traversal protection, static asset delivery, and a built-in web dashboard.

---

## 🌐 Quick Start

1. **Build** (Linux or WSL2 — requires `g++` 9+ or `clang++` 10+, `cmake` 3.16+, and `make` or `ninja`):
   ```bash
   cmake -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build
   ```
2. **Run:**
   ```bash
   ./build/AetherNet
   ```
3. **Open:** `http://127.0.0.1:8080/`

Serves both the API routes and static dashboard from `public/` (4 worker threads, `Ctrl+C` to stop).

---

## ✨ Key Features

* **Event-Driven Reactor:** Linux `epoll` with non-blocking `accept()` draining (`listen(1024)`), 4-thread worker pool, reverse-order shutdown, and mutex-guarded logging.
* **Path-Traversal Protection:** Double URL-decoded checks block `..`, `\`, `%2e%2e`, `%252e%252e`, `%5c`, and `%00`, plus `weakly_canonical` containment inside `public/` (`403 Forbidden`).
* **HTTP/1.1 Framing:** `std::string_view` parser enforces `Host` on HTTP/1.1, rejects malformed headers/NUL bytes, reads `Content-Length` bodies up to `1 MiB` (`16 KiB` headers, `413`/`431`), and supports `HEAD`, `OPTIONS`, and `405`.
* **RAII & Signal Safety:** Move-only `Socket` and `Epoll` wrappers, `MSG_NOSIGNAL` send loops, `2 s` client timeouts, and `sigaction` (`SIGINT`/`SIGTERM`).
* **Static Serving & Dashboard:** Serves `public/` assets with case-insensitive MIME lookup, custom `404.html` fallback, and a live browser tester.

---

## Technology Stack

* **Backend:** C++17, Linux POSIX syscalls (`epoll`, sockets, `sigaction`), CMake 3.16+ (zero third-party dependencies)
* **Frontend:** HTML5, CSS3, Vanilla JavaScript (ES6+), Fetch API

---

## API Endpoints

| Endpoint | Response | Description |
|---|---|---|
| `GET /` | `text/html` (`200`) | Web dashboard (`public/index.html`) |
| `GET /api/health` | `application/json` (`200`) | Status, engine name, version (`1.0.0`), stage (`8`) |
| `GET /about` | `text/plain` (`200`) | Engine summary |
| `POST /login` | `text/plain` (`200`) | URL-decoded form demo (`username=...`, no auth) |
| `GET /<file>` | Auto MIME (`200`) | Static files from `public/` |
| `HEAD` / `OPTIONS` | `200` (no body) / `204` | Headers with `Content-Length` / `Allow` |
| Invalid method / path / missing | `405` / `403` / `404` | `Allow` header / blocked traversal / `public/404.html` |

Responses use `Connection: close`.

---

## 🔮 Future Enhancements

* HTTP/1.1 persistent connections (`keep-alive`)
* In-memory static file caching
* Real password hashing and session authentication
* CLI flags for port, worker count, and static directory
* TLS/HTTPS support

---

## Author

*Built with ❤️ by* **Aditya**
