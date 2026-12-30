# ⚡ AetherNet

AetherNet is a lightweight, event-driven HTTP/1.1 web server written in modern C++17 with zero external runtime dependencies. It pairs Linux `epoll` multiplexing with a multi-threaded worker pool, HTTP request validation, path-traversal protection, and static asset delivery — bundled with an interactive browser dashboard.

---

## 🌐 Quick Start

1. **Build the server** in Linux or WSL2:
   ```bash
   cmake -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build
   ```
2. **Start the server:**
   ```bash
   ./build/AetherNet
   ```
3. **Open:** `http://127.0.0.1:8080/` in your browser.

The server serves both the API endpoints and the static web dashboard from `public/` — no separate HTTP server needed.

---

## ✨ Key Features

### ⚡ Event-Driven Reactor Architecture
Linux `epoll` handles incoming readiness events on a non-blocking listener socket (`listen(1024)` with accept draining), dispatching ready connections to a 4-thread worker pool with clean reverse-order shutdown and mutex-synchronized logging.

### 🛡️ Path Traversal & Input Protection
Double URL-decoded checks block literal and encoded traversal (`..`, `%2e%2e`, `%252e%252e`), backslashes (`\`, `%5c`), and null/control bytes (`%00`), paired with `weakly_canonical` containment inside `public/` to return `403 Forbidden`.

### 📨 HTTP/1.1 Parsing & Framing
Zero-`stringstream` `std::string_view` parser enforces `Host` on HTTP/1.1, rejects malformed headers and embedded NUL bytes, supports looped `Content-Length` reads (`16 KiB` header / `1 MiB` body limits with `431`/`413` responses), and handles `HEAD`, `OPTIONS`, and `405` cleanly.

### 🧱 RAII Networking & Signal Safety
Move-only `Socket` and `Epoll` wrappers prevent descriptor leaks, while `MSG_NOSIGNAL` send loops, `2 s` socket timeouts, and `sigaction` (`SIGINT`/`SIGTERM`) ensure reliable shutdown without `SIGPIPE` crashes.

### 📦 Static File Serving & Web Dashboard
Serves regular files from `public/` with case-insensitive MIME lookup, custom `404.html` fallback, and a built-in dark-theme dashboard for live health checks, URL-decoded form testing, and endpoint probes.

---

## Technology Stack

### Backend
* C++17 — core server, HTTP engine, router, and thread pool
* Linux POSIX syscalls (`epoll`, sockets, `sigaction`) — zero third-party dependencies
* CMake 3.16+ — build and CTest configuration

### Frontend
* HTML5, CSS3, Vanilla JavaScript (ES6+)
* Fetch API — live `/api/health` status and interactive endpoint tester

---

## Usage

### Prerequisites

* **Linux or WSL2** (uses Linux `epoll` and POSIX sockets)
* **Compiler:** `g++` 9+ or `clang++` 10+ (C++17)
* **Build tools:** `cmake` 3.16+ and `make` or `ninja`

### Build & Run

```bash
# Release build
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build

# Start on http://127.0.0.1:8080 (4 worker threads, Ctrl+C to stop)
./build/AetherNet
```

### Run Tests

```bash
ctest --test-dir build --output-on-failure
```

Runs 6 CTest targets (31 tests): `SocketTest`, `HttpTest`, `EpollTest`, `ThreadPoolTest`, `RouterTest`, and `ServerTest`.

---

## API Endpoints

### 🔌 Dynamic

| Endpoint | Response | Description |
|---|---|---|
| `GET /` | `text/html` (`200`) | Interactive web dashboard (`public/index.html`) |
| `GET /api/health` | `application/json` (`200`) | Server status, engine name, version (`1.0.0`), and stage (`8`) |
| `GET /about` | `text/plain` (`200`) | Engine summary |
| `POST /login` | `text/plain` (`200`) | URL-decoded form-parsing demo (`username=...`, no password/session auth) |

### 📁 Static & Error Handling

| Request | Response | Description |
|---|---|---|
| `GET /<file>` | Auto MIME (`200`) | Serves `.html`, `.css`, `.js`, `.png`, `.jpg`, `.jpeg`, `.svg`, `.ico`, `.json`, `.txt` from `public/` |
| `HEAD /<route>` | Empty body (`200`) | Returns headers with exact `Content-Length` |
| `OPTIONS /<route>` | `204 No Content` | Returns `Allow` header for registered routes |
| Unsupported method | `405 Method Not Allowed` | Includes `Allow` header |
| Traversal / escape | `403 Forbidden` | Blocks `..`, `\`, `%2e%2e`, `%252e%252e`, `%5c`, `%00`, and symlink escapes |
| Missing resource | `404 Not Found` | Serves `public/404.html` fallback |

Responses use `Connection: close` per request.

---

## 🔮 Future Enhancements

* HTTP/1.1 persistent connections (`keep-alive`) with idle timeout management
* In-memory static asset cache for hot files
* Real authentication with hashed passwords and session tokens
* Configurable port, host, worker count, and static directory via CLI flags
* TLS/HTTPS support

---

## Author

*Built with ❤️ by* **Aditya**
