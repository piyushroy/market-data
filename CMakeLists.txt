cmake_minimum_required(VERSION 3.10)
project(MarketDataOrderBook VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

set(SOURCES
    src/orderbook.cpp
    src/main.cpp
)

add_executable(orderbook_test ${SOURCES})

target_compile_options(orderbook_test PRIVATE -Wall -Wextra)