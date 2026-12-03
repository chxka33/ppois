cmake_minimum_required(VERSION 3.14)
project(Lab3 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_COVERAGE "Build with coverage instrumentation" OFF)
if(ENABLE_COVERAGE AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(--coverage -g -O0)
    add_link_options(--coverage)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

file(GLOB_RECURSE CORE_SOURCES CONFIGURE_DEPENDS "src/*.cpp")
add_library(museum_lib STATIC ${CORE_SOURCES})
target_include_directories(museum_lib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

add_executable(museum_cli main.cpp)
target_link_libraries(museum_cli PRIVATE museum_lib)

file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS "tests/*.cpp")
if(TEST_SOURCES)
    find_package(Catch2 3 QUIET)
    if(NOT Catch2_FOUND)
        include(FetchContent)
        FetchContent_Declare(
            Catch2
            GIT_REPOSITORY https://github.com/catchorg/Catch2.git
            GIT_TAG v3.5.2
        )
        FetchContent_MakeAvailable(Catch2)
        list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
    endif()

    enable_testing()
    include(Catch)

    add_executable(museum_tests ${TEST_SOURCES})
    target_link_libraries(museum_tests PRIVATE museum_lib Catch2::Catch2WithMain)
    catch_discover_tests(museum_tests)
endif()
