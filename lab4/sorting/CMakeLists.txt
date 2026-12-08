cmake_minimum_required(VERSION 3.14)
project(Lab4Sorting CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_COVERAGE "Build with coverage instrumentation" OFF)

add_library(lab4_sorting
    src/book.cpp
    src/sorting_network.cpp
)
target_include_directories(lab4_sorting PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

add_executable(sorting_cli cli/main.cpp)
target_link_libraries(sorting_cli PRIVATE lab4_sorting)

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

    add_executable(sorting_tests tests/sorting_test.cpp tests/book_test.cpp)
    target_link_libraries(sorting_tests PRIVATE lab4_sorting Catch2::Catch2WithMain)
    catch_discover_tests(sorting_tests)
endif()

if(ENABLE_COVERAGE AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
    target_compile_options(lab4_sorting PRIVATE --coverage -O0 -g)
    target_link_options(lab4_sorting PUBLIC --coverage)
    if(BUILD_TESTING)
        target_compile_options(sorting_tests PRIVATE --coverage -O0 -g)
        target_link_options(sorting_tests PRIVATE --coverage)
    endif()
endif()
