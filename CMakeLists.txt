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

# Server executable sources
set(SERVER_SOURCES
    src/main.cpp
)

add_executable(AetherNet ${SERVER_SOURCES})

target_compile_options(AetherNet PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

# Thread library support
find_package(Threads REQUIRED)
target_link_libraries(AetherNet PRIVATE Threads::Threads)
