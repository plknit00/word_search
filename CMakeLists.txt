cmake_minimum_required(VERSION 3.18)

project(word_search LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Boost REQUIRED)

include_directories(/opt/homebrew/include)

set(Boost_NO_BOOST_CMAKE ON)

include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_subdirectory(abseil-cpp)

add_executable(word_search_test
test.cc
word_search.cc
dict.cc
grid.cc
protocol.cc
)

target_include_directories(word_search_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(word_search_test
    GTest::gmock_main
)

add_executable(protocol_test
protocol_test.cc
word_search.cc
dict.cc
grid.cc
protocol.cc
)

target_include_directories(protocol_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(protocol_test
    GTest::gmock_main
)

include(GoogleTest)
gtest_discover_tests(word_search_test protocol_test)

add_executable(word_search
main.cc
word_search.cc
dict.cc
grid.cc
protocol.cc
message_sender.cc
)

target_include_directories(word_search PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(word_search absl::status)