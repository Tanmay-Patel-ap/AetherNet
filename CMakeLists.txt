cmake_minimum_required(VERSION 3.16)

project(AetherNet
    VERSION 1.0.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile commands for language servers
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(include)

# Thread library support
find_package(Threads REQUIRED)

# Server executable sources
set(SERVER_SOURCES
    src/main.cpp
    src/Socket.cpp
)

add_executable(AetherNet ${SERVER_SOURCES})

target_compile_options(AetherNet PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

target_link_libraries(AetherNet PRIVATE Threads::Threads)

# Optional local test suite (if present)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_socket.cpp")
    enable_testing()

    add_executable(test_socket
        tests/test_socket.cpp
        src/Socket.cpp
    )

    target_compile_options(test_socket PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )

    target_link_libraries(test_socket PRIVATE Threads::Threads)

    add_test(NAME SocketTest COMMAND test_socket)
endif()
