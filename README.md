# AetherNet

**A High-Performance, Event-Driven HTTP/1.1 Web Server Engine in C++17**

AetherNet is an open-source, modular HTTP web server engine being engineered from the ground up in modern C++17. The project aims to provide high-concurrency event-driven network I/O, worker thread pool execution, dynamic routing, and secure static asset delivery with zero external runtime dependencies.

---

## Project Status: Stage 4 (Kernel-Level I/O Multiplexing Wrapper - epoll)

The project is currently in active development. Below is the multi-stage implementation roadmap:

- [x] **Stage 1**: Project layout, strict C++17 compiler configuration, and CMake build pipeline.
- [x] **Stage 2**: RAII Socket abstraction with move semantics and `SO_REUSEADDR`.
- [x] **Stage 3**: HTTP/1.1 request parser and response builder engine.
- [x] **Stage 4**: Kernel-level I/O multiplexing wrapper (`epoll`).
- [ ] **Stage 5**: Multi-threaded worker pool with synchronized task queue.
- [ ] **Stage 6**: Router, path traversal security sanitizer, and static file server.
- [ ] **Stage 7**: Server orchestration and event loop integration.
- [ ] **Stage 8**: Interactive web assets and production documentation.

---

## Development & Update Log

### Update 0.4.0

#### Kernel I/O Multiplexing
• Implemented RAII `Epoll` wrapper encapsulating Linux `epoll_create1(0)`, `epoll_ctl`, and `epoll_wait`  
• Enforced strict move-only ownership semantics (`noexcept`) and deleted copy operations to prevent descriptor leaks  
• Implemented non-blocking connection polling with configurable timeouts and event masks (`EPOLLIN`)  
• Upgraded `src/main.cpp` event loop to multiplex master listener and active client connections concurrently via epoll  

---

## Current Project Structure

```
.
├── include/
│   ├── Epoll.h           # Linux epoll I/O multiplexing wrapper header
│   ├── HttpRequest.h     # HTTP/1.1 request parser header
│   ├── HttpResponse.h    # HTTP/1.1 response builder header
│   └── Socket.h          # RAII socket abstraction header
├── src/
│   ├── Epoll.cpp         # epoll_ctl and event loop wait implementation
│   ├── HttpRequest.cpp   # Request line, header & body parsing
│   ├── HttpResponse.cpp  # Status codes, headers & payload serialization
│   ├── Socket.cpp        # POSIX TCP socket implementation
│   └── main.cpp          # Multiplexed event loop entrypoint
├── public/               # Static asset directory (staged for web frontend)
├── .gitignore            # Git exclusion rules
├── CMakeLists.txt        # Build system configuration
└── README.md             # Project documentation & release log
```

---

## Building & Running (Stage 4)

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

Hello from AetherNet Stage 4! Path: /search
```

---

## License

This project is licensed under the MIT License.
