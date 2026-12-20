cmake_minimum_required(VERSION 3.16)

project(LinuxTunnel LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(ltp_protocol
    src/protocol.cpp
)


target_include_directories( ltp_protocol
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(
    ltp_protocol
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )

add_executable(ltp_server
    src/server.cpp
)

target_link_libraries(ltp_server
    PRIVATE ltp_protocol
)


add_executable(ltp_client
    src/client.cpp
)


target_link_libraries(ltp_client
    PRIVATE ltp_protocol
)

add_executable(protocol_tests
    tests/protocol_tests.cpp
)

target_link_libraries(protocol_tests
    PRIVATE ltp_protocol
)

enable_testing()

add_test(
    NAME protocol_tests
    COMMAND protocol_tests
)