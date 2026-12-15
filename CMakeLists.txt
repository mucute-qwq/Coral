cmake_minimum_required(VERSION 3.28)

include(FetchContent)
FetchContent_Declare(xclang
    GIT_REPOSITORY https://github.com/clice-io/xclang
    GIT_TAG 23.1.7.1)
FetchContent_MakeAvailable(xclang)
include(${xclang_SOURCE_DIR}/packages/cmake/xclang.cmake)

project(coral LANGUAGES CXX)
set(CORAL ${CMAKE_PROJECT_NAME})
set(CORAL_STATIC ${CORAL}_static)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(xclang REQUIRED CONFIG)

file(GLOB_RECURSE SOURCES src/*.cpp)
file(GLOB_RECURSE SOURCE_MODULES src/*.cppm)

add_library(${CORAL_STATIC} STATIC)
target_sources(${CORAL_STATIC} PUBLIC
    FILE_SET CXX_MODULES FILES ${SOURCE_MODULES}
)
target_link_libraries(${CORAL_STATIC} PUBLIC xclang::std)

add_executable(${CORAL} ${SOURCES})
target_link_libraries(${CORAL} PRIVATE ${CORAL_STATIC} xclang::std)