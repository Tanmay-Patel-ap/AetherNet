# AetherNet

**A High-Performance, Event-Driven HTTP/1.1 Web Server Engine in C++17**

AetherNet is an open-source, modular HTTP web server engine being engineered from the ground up in modern C++17. The project aims to provide high-concurrency event-driven network I/O, worker thread pool execution, dynamic routing, and secure static asset delivery with zero external runtime dependencies.

---

## Project Status: Stage 6 (Router, Path Traversal Security Sanitizer, and Static File Server)

The project is currently in active development. Below is the multi-stage implementation roadmap:

- [x] **Stage 1**: Project layout, strict C++17 compiler configuration, and CMake build pipeline.
- [x] **Stage 2**: RAII Socket abstraction with move semantics and `SO_REUSEADDR`.
- [x] **Stage 3**: HTTP/1.1 request parser and response builder engine.
- [x] **Stage 4**: Kernel-level I/O multiplexing wrapper (`epoll`).
- [x] **Stage 5**: Multi-threaded worker pool with synchronized task queue.
- [x] **Stage 6**: Router, path traversal security sanitizer, and static file server.
- [ ] **Stage 7**: Server orchestration and event loop integration.
- [ ] **Stage 8**: Interactive web assets and production documentation.

---

## Development & Update Log

### Update 0.6.0

#### Routing, Security Sanitization & Static File Engine
• Engineered flexible `Router` dispatch table mapping HTTP methods and paths to custom callback handlers (`std::function<HttpResponse(const HttpRequest&)>`)  
• Implemented `PathUtils` path traversal security sanitizer guarding against directory traversal attacks (`..`) and Windows path separators (`\`), returning `403 Forbidden`  
• Implemented RFC MIME type resolver (`MimeType`) mapping file extensions (`.html`, `.css`, `.js`, `.png`, `.jpg`, `.jpeg`, `.svg`, `.json`, `.txt`) to standard MIME types with `application/octet-stream` fallback  
• Built binary `FileServer` delivering static assets from disk with automatic MIME resolution and custom `404 Not Found` error page handling  
• Built application/x-www-form-urlencoded `FormParser` decoding key-value body parameters into associative lookups  
• Integrated `Router` and endpoint handlers into `src/main.cpp` worker thread pool execution pipeline  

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
│   ├── Socket.cpp        # POSIX TCP socket implementation
│   ├── ThreadPool.cpp    # Worker thread management & task queue scheduling
│   └── main.cpp          # Multi-threaded event loop entrypoint with routing
├── public/               # Static asset directory (staged for web frontend)
├── .gitignore            # Git exclusion rules
├── CMakeLists.txt        # Build system configuration
└── README.md             # Project documentation & release log
```

---

## Building & Running (Stage 6)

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
# 1. Test GET endpoint
curl -i http://localhost:8080/api/health

# 2. Test POST form endpoint
curl -i -X POST -d "username=admin" http://localhost:8080/login

# 3. Test path traversal protection (403 Forbidden)
curl -i --path-as-is http://localhost:8080/../etc/passwd

# 4. Test missing static asset fallback (404 Not Found)
curl -i http://localhost:8080/non_existent.html
```

---

## License

This project is licensed under the MIT License.
