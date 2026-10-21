# AetherNet

**A High-Performance, Event-Driven HTTP/1.1 Web Server Engine in C++17**

AetherNet is an open-source, modular HTTP web server engine being engineered from the ground up in modern C++17. The project aims to provide high-concurrency event-driven network I/O, worker thread pool execution, dynamic routing, and secure static asset delivery with zero external runtime dependencies.

---

## Project Status: Stage 5 (Multi-Threaded Worker Pool with Synchronized Task Queue)

The project is currently in active development. Below is the multi-stage implementation roadmap:

- [x] **Stage 1**: Project layout, strict C++17 compiler configuration, and CMake build pipeline.
- [x] **Stage 2**: RAII Socket abstraction with move semantics and `SO_REUSEADDR`.
- [x] **Stage 3**: HTTP/1.1 request parser and response builder engine.
- [x] **Stage 4**: Kernel-level I/O multiplexing wrapper (`epoll`).
- [x] **Stage 5**: Multi-threaded worker pool with synchronized task queue.
- [ ] **Stage 6**: Router, path traversal security sanitizer, and static file server.
- [ ] **Stage 7**: Server orchestration and event loop integration.
- [ ] **Stage 8**: Interactive web assets and production documentation.

---

## Development & Update Log

### Update 0.5.0

#### Thread Pool & Task Concurrency
• Implemented fixed-size worker `ThreadPool` utilizing standard C++17 threading primitives (`std::thread`, `std::mutex`, `std::condition_variable`)  
• Built thread-safe synchronized task queue dispatching arbitrary invocable closures (`std::function<void()>`)  
• Integrated RAII graceful teardown joining all active worker threads and draining pending tasks on server termination  
• Connected `ThreadPool` into `src/main.cpp` event loop: network I/O multiplexed by epoll, request processing executed across worker threads  

---

## Current Project Structure

```
.
├── include/
│   ├── Epoll.h           # Linux epoll I/O multiplexing wrapper header
│   ├── HttpRequest.h     # HTTP/1.1 request parser header
│   ├── HttpResponse.h    # HTTP/1.1 response builder header
│   ├── Socket.h          # RAII socket abstraction header
│   └── ThreadPool.h      # Synchronized multi-threaded worker pool header
├── src/
│   ├── Epoll.cpp         # epoll_ctl and event loop wait implementation
│   ├── HttpRequest.cpp   # Request line, header & body parsing
│   ├── HttpResponse.cpp  # Status codes, headers & payload serialization
│   ├── Socket.cpp        # POSIX TCP socket implementation
│   ├── ThreadPool.cpp    # Worker thread management & task queue scheduling
│   └── main.cpp          # Multi-threaded event loop entrypoint
├── public/               # Static asset directory (staged for web frontend)
├── .gitignore            # Git exclusion rules
├── CMakeLists.txt        # Build system configuration
└── README.md             # Project documentation & release log
```

---

## Building & Running (Stage 5)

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
AetherNet listening on http://localhost:8080 (4 worker threads, Ctrl+C to stop)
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

Hello from AetherNet Stage 5! Path: /search
```

---

## License

This project is licensed under the MIT License.
