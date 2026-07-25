cmake_minimum_required(VERSION 3.23)

# Project Name
project(AbacusRSA)
set(CMAKE_CXX_STANDARD 17)

# core library (abacus.cpp and rsa,cpp compiled together)
add_library(abacus_rsa_lib STATIC
    src/abacus.cpp
    src/rsa.cpp
)

# tells library where headers are 
target_include_directories( abacus_rsa_lib
    PRIVATE
        include
)

# demo executable ( demo.cpp linked against library)
add_executable( demo
    examples/demo.cpp
)
target_link_libraries(demo abacus_rsa_lib)

# Catch2
include(FetchContent)
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        v3.15.2
)
FetchContent_MakeAvailable(Catch2)

# test executable (test files linked to library)
add_executable( tests
    tests/test_abacus.cpp
    tests/test_rsa.cpp
)

target_link_libraries(tests abacus_rsa_lib Catch2::Catch2WithMain)