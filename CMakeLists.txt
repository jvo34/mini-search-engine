cmake_minimum_required(VERSION 3.14)
project(MiniSearchEngine VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(LIB_SOURCES
    src/TextProcessor.cpp
    src/InvertedIndex.cpp
    src/DocumentLoader.cpp
    src/SnippetGenerator.cpp
    src/SearchEngine.cpp
)

add_library(searchengine STATIC ${LIB_SOURCES})
target_include_directories(searchengine PUBLIC include)

add_executable(mini-search-engine src/main.cpp)
target_link_libraries(mini-search-engine PRIVATE searchengine)

# To build tests: cmake -DBUILD_TESTS=ON .. (requires GoogleTest)
# macOS:  brew install googletest
# Ubuntu: sudo apt-get install libgtest-dev
option(BUILD_TESTS "Build GoogleTest unit tests" OFF)
if(BUILD_TESTS)
    find_package(GTest REQUIRED)
    enable_testing()
    add_executable(run_tests
        tests/TextProcessorTests.cpp
        tests/SearchEngineTests.cpp
    )
    target_link_libraries(run_tests PRIVATE searchengine GTest::GTest GTest::Main)
    add_test(NAME all_tests COMMAND run_tests)
endif()
