# AetherNet

**A High-Performance, Event-Driven HTTP/1.1 Web Server Engine in C++17**

AetherNet is an open-source, modular HTTP web server engine being engineered from the ground up in modern C++17. The project aims to provide high-concurrency event-driven network I/O, worker thread pool execution, dynamic routing, and secure static asset delivery with zero external runtime dependencies.

---

## Project Status: Stage 7 (Server Orchestration and Event Loop Integration)

The project is currently in active development. Below is the multi-stage implementation roadmap:

- [x] **Stage 1**: Project layout, strict C++17 compiler configuration, and CMake build pipeline.
- [x] **Stage 2**: RAII Socket abstraction with move semantics and `SO_REUSEADDR`.
- [x] **Stage 3**: HTTP/1.1 request parser and response builder engine.
- [x] **Stage 4**: Kernel-level I/O multiplexing wrapper (`epoll`).
- [x] **Stage 5**: Multi-threaded worker pool with synchronized task queue.
- [x] **Stage 6**: Router, path traversal security sanitizer, and static file server.
- [x] **Stage 7**: Server orchestration and event loop integration.
- [ ] **Stage 8**: Interactive web assets and production documentation.

---

## Development & Update Log

### Update 0.7.0

#### Server Orchestration & Event Loop Architecture
• Engineered top-level `Server` class encapsulating socket listening, epoll reactor loop, thread pool execution, and routing pipeline into a single unified engine  
• Implemented non-blocking event dispatching delegating incoming client descriptor I/O to worker threads while preserving master listener multiplexing  
• Configured default production route registration (`/`, `/about`, `/api/health`, `/login`) with dynamic route extensibility via `getRouter()`  
• Integrated atomic lifecycle state management (`running`) with thread-safe `stop()` allowing signal handlers to trigger clean, graceful server shutdowns  
• Streamlined `src/main.cpp` entrypoint into a clean signal-aware runner delegating all server lifecycle management to `Server`  

---

## Current Project Structure

```
.
├── include/
│   ├── Epoll.h           # Linux epoll I/O multiplexing wrapper header
│   ├── FileServer.h      # Static file delivery and 404 handler header
│   ├── FormParser.h      # URL-encoded form body parser header
│   ├── HttpRequest.h     # HTTP/1.1 request parser header
│   ├── HttpResponse.h    # HTTP/1.1 response builder header
│   ├── MimeType.h        # File extension to MIME type dictionary header
│   ├── PathUtils.h       # Path traversal security sanitizer header
│   ├── Router.h          # Method/path routing dispatch table header
│   ├── Server.h          # Unified server orchestrator and engine header
│   ├── Socket.h          # RAII socket abstraction header
│   └── ThreadPool.h      # Synchronized multi-threaded worker pool header
├── src/
│   ├── Epoll.cpp         # epoll_ctl and event loop wait implementation
│   ├── FileServer.cpp    # Binary file I/O & static response generation
│   ├── FormParser.cpp    # URL-encoded key-value parsing implementation
│   ├── HttpRequest.cpp   # Request line, header & body parsing
│   ├── HttpResponse.cpp  # Status codes, headers & payload serialization
│   ├── MimeType.cpp      # Extension to MIME type lookup table
│   ├── PathUtils.cpp     # Directory traversal check implementation
│   ├── Router.cpp        # Route lookup, security check & fallback delivery
│   ├── Server.cpp        # Server orchestration & event loop implementation
│   ├── Socket.cpp        # POSIX TCP socket implementation
│   ├── ThreadPool.cpp    # Worker thread management & task queue scheduling
│   └── main.cpp          # Signal-aware server entrypoint
├── public/               # Static asset directory (staged for web frontend)
├── .gitignore            # Git exclusion rules
├── CMakeLists.txt        # Build system configuration
└── README.md             # Project documentation & release log
```

---

## Building & Running (Stage 7)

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
# 1. Health check endpoint (JSON)
curl -i http://localhost:8080/api/health

# 2. About page endpoint
curl -i http://localhost:8080/about

# 3. Form login endpoint
curl -i -X POST -d "username=admin" http://localhost:8080/login

# 4. Security traversal test (403 Forbidden)
curl -i --path-as-is http://localhost:8080/../etc/passwd
```

---

## License

This project is licensed under the MIT License.
