cmake_minimum_required(VERSION 3.28)
project(onboard LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_compile_options(-Wall -Wextra -Wpedantic -Werror)
include_directories(src)

add_library(events INTERFACE)
add_library(legacy INTERFACE)

foreach(feature speed_monitoring brake_supervision event_recording)
    add_library(${feature} INTERFACE)
    target_link_libraries(${feature} INTERFACE events)
endforeach()

add_library(legacy_adapter INTERFACE)
target_link_libraries(legacy_adapter INTERFACE events legacy)

enable_testing()

add_executable(behaviour_test tests/behaviour_test.cpp)
target_link_libraries(behaviour_test PRIVATE speed_monitoring brake_supervision event_recording legacy_adapter)
add_test(NAME behaviour COMMAND behaviour_test)

add_executable(architecture_test tests/architecture_test.cpp)
add_test(NAME architecture COMMAND architecture_test ${CMAKE_CURRENT_SOURCE_DIR}/src)
