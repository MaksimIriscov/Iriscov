cmake_minimum_required(VERSION 3.16)
project(BasicUT)

set(BasicUT_SRCS
    src/main.cpp
    src/Converter.cpp
    src/Converter.h
    src/MassConverter.cpp
    src/MassConverter.h
)

add_executable(BasicUT
    ${BasicUT_SRCS}
)

# Tests
set(BasicUT_TESTS_SRCS
    tests/testMain.cpp
    src/Converter.cpp
    src/MassConverter.cpp
)

add_executable(BasicUTRunner
    ${BasicUT_TESTS_SRCS}
)

enable_testing()
add_test(NAME BasicUTRunner COMMAND BasicUTRunner)
