cmake_minimum_required(VERSION 3.20)
project(nog VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(nog_lib
    src/logger.cpp
    src/formats.cpp
    src/cli_parser.cpp
    src/conversion_service.cpp
    src/command_handler.cpp
    src/registry.cpp)
target_include_directories(nog_lib PUBLIC include)

add_executable(nog src/main.cpp)
target_link_libraries(nog PRIVATE nog_lib)

include(CTest)
add_subdirectory(tests)