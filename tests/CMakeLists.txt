include(FetchContent)
FetchContent_Declare(Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.5.2)
FetchContent_MakeAvailable(Catch2)

add_executable(nog_tests
    cli/test_cli_parser.cpp
    cli/test_command_handler.cpp
    core/test_formats.cpp
    core/test_converter.cpp
    core/test_batch.cpp
    core/test_registry.cpp
    converters/test_image_converter.cpp)
target_link_libraries(nog_tests PRIVATE nog_lib Catch2::Catch2WithMain)
target_compile_definitions(nog_tests PRIVATE
    NOG_TEST_FILES_DIR="${CMAKE_SOURCE_DIR}/test_files")

list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)
catch_discover_tests(nog_tests)