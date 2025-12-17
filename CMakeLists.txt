cmake_minimum_required(VERSION 3.16)
project(lab07_async LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

add_executable(lab07
    src/main.cpp
    src/World.cpp
    src/Factory.cpp
    src/NPCType.cpp
    src/FightVisitor.cpp
    src/Observers.cpp
)

target_include_directories(lab07 PRIVATE include)

if (UNIX)
    target_link_libraries(lab07 PRIVATE pthread)
endif()

enable_testing()

include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(lab07_tests
    tests/test_params.cpp
    tests/test_factory.cpp
    tests/test_fight.cpp
    src/Factory.cpp
    src/NPCType.cpp
    src/FightVisitor.cpp
)

target_include_directories(lab07_tests PRIVATE include)

target_link_libraries(lab07_tests
    gtest
    gtest_main
    pthread
)

add_test(NAME Lab07UnitTests COMMAND lab07_tests)
