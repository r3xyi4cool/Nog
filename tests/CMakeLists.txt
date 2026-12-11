include(FetchContent)
FetchContent_Declare(Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.5.2)
FetchContent_MakeAvailable(Catch2)

add_executable(nog_tests
    test_cli_parser.cpp
    test_formats.cpp
    test_converter.cpp
    test_command_handler.cpp
    test_registry.cpp)
target_link_libraries(nog_tests PRIVATE nog_lib Catch2::Catch2WithMain)

list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)
catch_discover_tests(nog_tests)