cmake_minimum_required(VERSION 3.14)
project(BankersAlgorithmSimulator 
    VERSION 1.0.0
    DESCRIPTION "Banker's Algorithm Deadlock Avoidance Simulator"
    LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Platform detection
if(WIN32)
    set(PLATFORM_WINDOWS TRUE)
    message(STATUS "Building for Windows")
elseif(UNIX AND NOT APPLE)
    set(PLATFORM_LINUX TRUE)
    message(STATUS "Building for Linux")
endif()

# Build output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Core library sources
set(CORE_SOURCES
    src/banker.cpp
    src/safety_algorithm.cpp
    src/request_handler.cpp
    src/utils.cpp
    src/logger.cpp
    src/request_generator.cpp
    src/input_handler.cpp
)

set(CORE_HEADERS
    include/banker.h
    include/safety_algorithm.h
    include/request_handler.h
    include/utils.h
    include/logger.h
    include/request_generator.h
    include/types.h
    include/input_handler.h
)

# Create core library
add_library(bankers_core STATIC ${CORE_SOURCES} ${CORE_HEADERS})
target_include_directories(bankers_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Platform-specific settings for core
if(PLATFORM_LINUX)
    target_link_libraries(bankers_core PUBLIC pthread)
    target_compile_definitions(bankers_core PRIVATE LINUX_BUILD=1)
elseif(PLATFORM_WINDOWS)
    target_compile_definitions(bankers_core PRIVATE WINDOWS_BUILD=1)
endif()

# Compiler flags
if(MSVC)
    target_compile_options(bankers_core PRIVATE /W4 /permissive- /std:c++17)
else()
    target_compile_options(bankers_core PRIVATE -Wall -Wextra -Wpedantic -std=c++17)
endif()

# GUI Application (GTK3) - Linux only
if(PLATFORM_LINUX)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(GTK3 REQUIRED gtk+-3.0)

    set(GUI_SOURCES
        gui/main.cpp
        gui/main_window.cpp
        gui/matrix_display.cpp
        gui/request_form.cpp
        gui/status_banner.cpp
        gui/log_viewer.cpp
    )

    set(GUI_HEADERS
        gui/main_window.h
        gui/matrix_display.h
        gui/request_form.h
        gui/status_banner.h
        gui/log_viewer.h
    )

    add_executable(bankers_simulator_gui ${GUI_SOURCES} ${GUI_HEADERS})
    target_include_directories(bankers_simulator_gui PRIVATE ${GTK3_INCLUDE_DIRS} ${CMAKE_CURRENT_SOURCE_DIR}/include)
    target_link_directories(bankers_simulator_gui PRIVATE ${GTK3_LIBRARY_DIRS})
    target_link_libraries(bankers_simulator_gui PUBLIC bankers_core ${GTK3_LIBRARIES} pthread)
    target_compile_options(bankers_simulator_gui PRIVATE ${GTK3_CFLAGS_OTHER})

    message(STATUS "GTK3 GUI executable will be built: bankers_simulator_gui")
else()
    message(STATUS "Skipping GTK3 GUI (Linux only)")
endif()

# Batch/CLI processor
add_executable(bankers_batch_processor src/batch_processor.cpp)
target_link_libraries(bankers_batch_processor PUBLIC bankers_core)
target_include_directories(bankers_batch_processor PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Test runner
enable_testing()
add_executable(bankers_test_runner tests/test_runner.cpp)
target_link_libraries(bankers_test_runner PUBLIC bankers_core)
target_include_directories(bankers_test_runner PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_test(NAME TestRunner COMMAND bankers_test_runner)

# Copy test data to build directory
file(GLOB TEST_DATA_FILES "tests/*.txt")
foreach(TEST_FILE ${TEST_DATA_FILES})
    configure_file(${TEST_FILE} ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/ COPYONLY)
endforeach()

# Summary
message(STATUS "========== Build Configuration ==========")
message(STATUS "Project: ${PROJECT_NAME} v${PROJECT_VERSION}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
if(PLATFORM_LINUX)
    message(STATUS "Platform: Linux (with GTK3 GUI)")
elseif(PLATFORM_WINDOWS)
    message(STATUS "Platform: Windows")
endif()
message(STATUS "Output Directory: ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
message(STATUS "=========================================")
