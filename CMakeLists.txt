cmake_minimum_required(VERSION 3.16)

project(AetherNet
    VERSION 1.0.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(include)

find_package(Threads REQUIRED)

set(SERVER_SOURCES
    src/main.cpp
    src/Socket.cpp
    src/HttpRequest.cpp
    src/HttpResponse.cpp
    src/Epoll.cpp
    src/ThreadPool.cpp
    src/PathUtils.cpp
    src/MimeType.cpp
    src/FileServer.cpp
    src/FormParser.cpp
    src/Router.cpp
    src/Server.cpp
)

add_executable(AetherNet ${SERVER_SOURCES})

target_compile_options(AetherNet PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

target_link_libraries(AetherNet PRIVATE Threads::Threads)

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

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_http.cpp")
    enable_testing()

    add_executable(test_http
        tests/test_http.cpp
        src/HttpRequest.cpp
        src/HttpResponse.cpp
    )

    target_compile_options(test_http PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )

    target_link_libraries(test_http PRIVATE Threads::Threads)

    add_test(NAME HttpTest COMMAND test_http)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_epoll.cpp")
    enable_testing()

    add_executable(test_epoll
        tests/test_epoll.cpp
        src/Epoll.cpp
    )

    target_compile_options(test_epoll PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )

    target_link_libraries(test_epoll PRIVATE Threads::Threads)

    add_test(NAME EpollTest COMMAND test_epoll)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_threadpool.cpp")
    enable_testing()

    add_executable(test_threadpool
        tests/test_threadpool.cpp
        src/ThreadPool.cpp
    )

    target_compile_options(test_threadpool PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )

    target_link_libraries(test_threadpool PRIVATE Threads::Threads)

    add_test(NAME ThreadPoolTest COMMAND test_threadpool)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_router.cpp")
    enable_testing()

    add_executable(test_router
        tests/test_router.cpp
        src/HttpRequest.cpp
        src/HttpResponse.cpp
        src/PathUtils.cpp
        src/MimeType.cpp
        src/FileServer.cpp
        src/FormParser.cpp
        src/Router.cpp
    )

    target_compile_options(test_router PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )

    target_link_libraries(test_router PRIVATE Threads::Threads)

    add_test(NAME RouterTest COMMAND test_router)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_server.cpp")
    enable_testing()

    add_executable(test_server
        tests/test_server.cpp
        src/Socket.cpp
        src/HttpRequest.cpp
        src/HttpResponse.cpp
        src/Epoll.cpp
        src/ThreadPool.cpp
        src/PathUtils.cpp
        src/MimeType.cpp
        src/FileServer.cpp
        src/FormParser.cpp
        src/Router.cpp
        src/Server.cpp
    )

    target_compile_options(test_server PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )

    target_link_libraries(test_server PRIVATE Threads::Threads)

    add_test(NAME ServerTest COMMAND test_server)
endif()
