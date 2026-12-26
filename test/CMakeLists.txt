cmake_minimum_required(VERSION 3.25)

# project name
project(test)

set(EXECUTABLE_OUTPUT_PATH "${PROJECT_BINARY_DIR}")

include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${PROJECT_SOURCE_DIR})

# Find gtest
find_package(GTest REQUIRED)

if(NOT DEFINED TEST_OUTPUT)
    set(TEST_OUTPUT "${CMAKE_CURRENT_BINARY_DIR}")
endif()

set(target runUnitTests)
set(SRC
    ${PROJECT_SOURCE_DIR}/basic.cpp
)
source_group("src" FILES ${SRC})

add_executable(${target} ${SRC} ${PROJECT_SOURCE_DIR}/main.cpp)

# c++14 on android (CMAKE_CXX_STANDARD doesn't work with the Android Toolchain)
if (ANDROID)
    target_compile_options(${target} PUBLIC -std=c++14)
endif()

# use warnings and errors
if (MSVC)
    target_compile_options(${target} PUBLIC /W4 /WX)
else()
    target_compile_options(${target} PUBLIC -Wall -Wextra -Werror)
endif()

# add parallel build for MSVC
if (MSVC)
    target_compile_options(${target} PUBLIC /MP)
endif()

target_link_libraries(${target} PRIVATE gltf2-loader GTest::gtest)

# Read the model fixtures directly so changes do not require reconfiguring CMake.
add_test(NAME UnitTests COMMAND ${target} --gtest_output=xml:${TEST_OUTPUT}/UnitTests.xml
         WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
