cmake_minimum_required(VERSION 3.14)
project(Pinpoint LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# Avoids a harmless download warning on newer CMake versions
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

# Downloads the same JSON library version for everyone
include(FetchContent)
FetchContent_Declare(json
    URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
    URL_HASH SHA256=42f6e95cad6ec532fd372391373363b62a14af6d771056dbfc86160e6dfff7aa
)
FetchContent_MakeAvailable(json)
find_package(Threads REQUIRED)

# Settings every program needs
add_library(pinpoint_common INTERFACE)
target_include_directories(pinpoint_common INTERFACE include)
target_link_libraries(pinpoint_common INTERFACE nlohmann_json::nlohmann_json Threads::Threads)
target_compile_options(pinpoint_common INTERFACE
    $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-Wall -Wextra>)

enable_testing()

# Adds a test only once both of its files exist, so unfinished parts don't break the build
function(add_part_test name source test)
    if(EXISTS ${CMAKE_SOURCE_DIR}/${source} AND EXISTS ${CMAKE_SOURCE_DIR}/${test})
        add_executable(${name} ${source} ${test})
        target_link_libraries(${name} PRIVATE pinpoint_common)
        # Keep assert() on in every build type
        target_compile_options(${name} PRIVATE
            $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-UNDEBUG>)
        # Run from the main folder so config.json is found
        add_test(NAME ${name} COMMAND ${name} WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
    else()
        message(STATUS "Skipping ${name}: needs ${source} and ${test}")
    endif()
endfunction()

add_part_test(test_logger   src/event_logger.cpp     tests/test_logger.cpp)
add_part_test(test_recorder src/session_recorder.cpp tests/test_recorder.cpp)
add_part_test(test_config   src/config.cpp           tests/test_config.cpp)

# The demo needs all three parts
set(DEMO_SOURCES src/main.cpp src/event_logger.cpp src/session_recorder.cpp src/config.cpp)
set(DEMO_READY TRUE)
foreach(file ${DEMO_SOURCES})
    if(NOT EXISTS ${CMAKE_SOURCE_DIR}/${file})
        set(DEMO_READY FALSE)
        message(STATUS "Skipping demo: needs ${file}")
    endif()
endforeach()
if(DEMO_READY)
    add_executable(demo ${DEMO_SOURCES})
    target_link_libraries(demo PRIVATE pinpoint_common)
endif()