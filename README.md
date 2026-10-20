# AetherNet

**A High-Performance, Event-Driven HTTP/1.1 Web Server Engine in C++17**

AetherNet is an open-source, modular HTTP web server engine being engineered from the ground up in modern C++17. The project aims to provide high-concurrency event-driven network I/O, worker thread pool execution, dynamic routing, and secure static asset delivery with zero external runtime dependencies.

---

## Project Status: Stage 1 (Foundation & Build System)

The project is currently in early active development. Below is the multi-stage implementation roadmap:

- [x] **Stage 1**: Project layout, strict C++17 compiler configuration, and CMake build pipeline.
- [ ] **Stage 2**: RAII Socket abstraction with move semantics and `SO_REUSEADDR`.
- [ ] **Stage 3**: HTTP/1.1 request parser and response builder engine.
- [ ] **Stage 4**: Kernel-level I/O multiplexing wrapper (`epoll`).
- [ ] **Stage 5**: Multi-threaded worker pool with synchronized task queue.
- [ ] **Stage 6**: Router, path traversal security sanitizer, and static file server.
- [ ] **Stage 7**: Server orchestration and event loop integration.
- [ ] **Stage 8**: Interactive web assets and production documentation.

---

## Current Project Structure

```
.
├── include/          # Header files directory (staged for upcoming modules)
├── src/
│   └── main.cpp      # Server initialization entrypoint
├── public/           # Static asset directory (staged for web frontend)
├── .gitignore        # Git exclusion rules
├── CMakeLists.txt    # Build system configuration
└── README.md         # Project documentation & roadmap
```

---

## Building & Running (Stage 1)

### Prerequisites
- **Compiler**: GCC 9+ or Clang 10+ (supporting C++17)
- **Build System**: CMake 3.16+ & Ninja or Make

### Build Steps
```bash
# 1. Configure build files
cmake -B build -DCMAKE_BUILD_TYPE=Release

# 2. Compile project
cmake --build build

# 3. Run the initial binary
./build/AetherNet
```

Expected output:
```text
AetherNet Server Engine initializing...
```

---

## License

This project is licensed under the MIT License.
