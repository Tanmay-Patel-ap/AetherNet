# AetherNet

**A High-Performance, Event-Driven HTTP/1.1 Web Server Engine in C++17**

AetherNet is an open-source, modular HTTP web server engine being engineered from the ground up in modern C++17. The project aims to provide high-concurrency event-driven network I/O, worker thread pool execution, dynamic routing, and secure static asset delivery with zero external runtime dependencies.

---

## Project Status: Stage 2 (RAII Socket Abstraction & Networking Baseline)

The project is currently in active development. Below is the multi-stage implementation roadmap:

- [x] **Stage 1**: Project layout, strict C++17 compiler configuration, and CMake build pipeline.
- [x] **Stage 2**: RAII Socket abstraction with move semantics and `SO_REUSEADDR`.
- [ ] **Stage 3**: HTTP/1.1 request parser and response builder engine.
- [ ] **Stage 4**: Kernel-level I/O multiplexing wrapper (`epoll`).
- [ ] **Stage 5**: Multi-threaded worker pool with synchronized task queue.
- [ ] **Stage 6**: Router, path traversal security sanitizer, and static file server.
- [ ] **Stage 7**: Server orchestration and event loop integration.
- [ ] **Stage 8**: Interactive web assets and production documentation.

---

## Development & Update Log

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
│   └── Socket.h          # RAII socket abstraction header
├── src/
│   ├── Socket.cpp        # POSIX TCP socket implementation
│   └── main.cpp          # Server initialization entrypoint
├── public/               # Static asset directory (staged for web frontend)
├── .gitignore            # Git exclusion rules
├── CMakeLists.txt        # Build system configuration
└── README.md             # Project documentation & release log
```

---

## Building & Running (Stage 2)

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
====================================================
       AetherNet Server Engine - Stage 2 Demo       
====================================================
[INFO] Initializing RAII Socket abstraction...
[INFO] Server active and listening on http://127.0.0.1:8080
[INFO] Connect via browser: http://localhost:8080
[INFO] Or via terminal:    curl http://localhost:8080
[INFO] Press Ctrl+C to terminate cleanly.
----------------------------------------------------
```

Test connecting from a separate terminal window or browser:
```bash
curl http://localhost:8080
```

Response:
```text
=========================================
 Hello from AetherNet Engine (Stage 2)!
 RAII Socket & SO_REUSEADDR operational.
 Connection count: 1
=========================================
```

---

## License

This project is licensed under the MIT License.
