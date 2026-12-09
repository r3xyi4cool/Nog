# nog

A small command-line file converter written in C++17.

## Status

- **Phase 1: done.** Single-file prototype with argument parsing, validation checks and basic commands.
- **Phase 2: in progress.** CMake build, modules (logger, CLI parser, converter, command handler) and tests.

Actual file conversion is not implemented yet.

## Build

    cmake -S . -B build
    cmake --build build

## Usage

    ./build/nog help
    ./build/nog format
    ./build/nog convert <from> <to> [--override]