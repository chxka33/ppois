cmake_minimum_required(VERSION 3.14)
project(Lab4Graph CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_COVERAGE "Build with coverage instrumentation" OFF)

add_library(lab4_graph INTERFACE)
target_include_directories(lab4_graph INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")

add_executable(graph_cli cli/main.cpp)
target_link_libraries(graph_cli PRIVATE lab4_graph)

include(CTest)
if(BUILD_TESTING)
    include(FetchContent)
    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.5.2
    )
    FetchContent_MakeAvailable(Catch2)
    list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
    include(Catch)

    add_executable(graph_tests tests/graph_test.cpp)
    target_link_libraries(graph_tests PRIVATE lab4_graph Catch2::Catch2WithMain)
    catch_discover_tests(graph_tests)
endif()

if(ENABLE_COVERAGE AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
    if(BUILD_TESTING)
        target_compile_options(graph_tests PRIVATE --coverage -O0 -g)
        target_link_options(graph_tests PRIVATE --coverage)
    endif()
endif()
