cmake_minimum_required(VERSION 3.14)
project(ProcessLab VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile commands for IDEs and static analysis tools
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Library containing all core simulation logic (reused by CLI and tests)
add_library(processlab_core STATIC
    src/Process.cpp
    src/FCFS.cpp
    src/SJF.cpp
    src/SRTF.cpp
    src/RoundRobin.cpp
    src/PriorityScheduling.cpp
    src/Scheduler.cpp
    src/GanttChart.cpp
    src/PerformanceAnalyzer.cpp
)

target_include_directories(processlab_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(processlab_core PUBLIC /W4 /EHsc)
else()
    target_compile_options(processlab_core PUBLIC -Wall -Wextra -Wpedantic)
endif()

# Command-line application
add_executable(processlab
    src/main.cpp
)

target_link_libraries(processlab
    PRIVATE
        processlab_core
)

# Automated testing via CTest
include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
