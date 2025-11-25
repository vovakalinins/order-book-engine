cmake_minimum_required(VERSION 3.20)
project(MatchingEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_TESTS "Build unit tests" ON)

# -----------------------------
# Library: orderbook
# -----------------------------
add_library(orderbook
    src/order.cpp
    src/order_book.cpp
    src/trade.cpp
)

target_include_directories(orderbook
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_compile_options(orderbook
    PRIVATE
        -O3
        -Wall
        -Wextra
        -Wpedantic
        -march=native
)

# -----------------------------
# Executable: matching_engine CLI
# -----------------------------
add_executable(matching_engine
    src/main.cpp
)

target_link_libraries(matching_engine
    PRIVATE
        orderbook
)

target_compile_options(matching_engine
    PRIVATE
        -O3
        -Wall
        -Wextra
        -Wpedantic
        -march=native
)

# -----------------------------
# Unit Tests (GoogleTest)
# -----------------------------
if(BUILD_TESTS)
    include(FetchContent)

    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    )

    FetchContent_MakeAvailable(googletest)

    enable_testing()

    add_executable(orderbook_tests
        tests/test_basic.cpp
        tests/test_matching.cpp
        tests/test_cancellation.cpp
    )

    target_link_libraries(orderbook_tests
        PRIVATE
            orderbook
            gtest_main
    )

    target_compile_options(orderbook_tests
        PRIVATE
            -O3
            -Wall
            -Wextra
            -Wpedantic
            -march=native
    )

    add_test(NAME OrderBookTests COMMAND orderbook_tests)
endif()
