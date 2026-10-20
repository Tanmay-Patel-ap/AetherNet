# AetherNet

**A High-Performance, Event-Driven HTTP/1.1 Web Server Engine in C++17**

AetherNet is an open-source, modular HTTP web server engine being engineered from the ground up in modern C++17. The project aims to provide high-concurrency event-driven network I/O, worker thread pool execution, dynamic routing, and secure static asset delivery with zero external runtime dependencies.

---

## Project Status: Stage 3 (HTTP/1.1 Request Parser & Response Builder Engine)

The project is currently in active development. Below is the multi-stage implementation roadmap:

- [x] **Stage 1**: Project layout, strict C++17 compiler configuration, and CMake build pipeline.
- [x] **Stage 2**: RAII Socket abstraction with move semantics and `SO_REUSEADDR`.
- [x] **Stage 3**: HTTP/1.1 request parser and response builder engine.
- [ ] **Stage 4**: Kernel-level I/O multiplexing wrapper (`epoll`).
- [ ] **Stage 5**: Multi-threaded worker pool with synchronized task queue.
- [ ] **Stage 6**: Router, path traversal security sanitizer, and static file server.
- [ ] **Stage 7**: Server orchestration and event loop integration.
- [ ] **Stage 8**: Interactive web assets and production documentation.

---

## Development & Update Log

### Update 0.3.0

#### HTTP Protocol Engine
• Implemented `HttpRequest` parser decoding request methods, URI paths, protocol versions, headers, and payload bodies  
• Engineered RFC 7230 compliant case-insensitive header lookup ensuring seamless header retrieval regardless of client capitalization  
• Added URL query parameter decomposition isolating target paths from query parameters (e.g., `/search?q=test`)  
• Implemented lean `HttpResponse` builder with automatic `Content-Length` computation and standard server headers  
• Upgraded server entrypoint in `src/main.cpp` to parse incoming HTTP streams dynamically and reject malformed requests with `400 Bad Request`  

---

### Update 0.2.0

#### Networking & Sockets
• Implemented RAII `Socket` wrapper providing automatic file descriptor lifecycle management and leak prevention  
• Enforced strict move-only semantics (`noexcept` move constructor and assignment, deleted copy operations)  
• Integrated `SO_REUSEADDR` socket option on binding to eliminate `EADDRINUSE` port-locking errors during rapid server restarts  
• Added non-blocking mode configuration via POSIX `fcntl` flags for future event loop integration  
• Implemented a full-transmission `send()` loop to eliminate partial send data truncation  

#### Testing & Quality Assurance
• Built comprehensive automated test harness validating descriptor lifecycle, move transfers, port rebinding, and full TCP loopback communication  
• Verified negative error scenarios: uninitialized descriptor rejection, multiple close idempotency, moved-from state protection, simultaneous port collisions (`EADDRINUSE`), and abrupt peer disconnections (EOF handling)  

---

## Current Project Structure

```
.
├── include/
│   ├── HttpRequest.h     # HTTP/1.1 request parser header
│   ├── HttpResponse.h    # HTTP/1.1 response builder header
│   └── Socket.h          # RAII socket abstraction header
├── src/
│   ├── HttpRequest.cpp   # Request line, header & body parsing
│   ├── HttpResponse.cpp  # Status codes, headers & payload serialization
│   ├── Socket.cpp        # POSIX TCP socket implementation
│   └── main.cpp          # Server initialization entrypoint
├── public/               # Static asset directory (staged for web frontend)
├── .gitignore            # Git exclusion rules
├── CMakeLists.txt        # Build system configuration
└── README.md             # Project documentation & release log
```

---

## Building & Running (Stage 3)

### Prerequisites
- **Compiler**: GCC 9+ or Clang 10+ (supporting C++17)
- **Build System**: CMake 3.16+ & Ninja or Make
- **Environment**: Linux or WSL2 (POSIX networking headers)

### 1. Build the Project
```bash
# Configure build
cmake -B build -DCMAKE_BUILD_TYPE=Release

# Compile all targets
cmake --build build
```

### 2. Run Live Interactive Server Demo
```bash
./build/AetherNet
```

Expected startup output:
```text
AetherNet listening on http://localhost:8080 (Ctrl+C to stop)
```

Test connecting from a separate terminal window or browser:
```bash
curl -i http://localhost:8080/search?q=aethernet
```

Response:
```text
HTTP/1.1 200 OK
Content-Type: text/plain
Connection: close
Server: AetherNet
Content-Length: 44

Hello from AetherNet Stage 3! Path: /search
```

---

## License

This project is licensed under the MIT License.
