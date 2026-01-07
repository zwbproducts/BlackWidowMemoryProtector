# ============================================================================
# Copyright (c) 2026 Zero Turn Gravity Worldwide
# All Rights Reserved.
#
# Chief Designer & Architect: Zebbediah Winston Beck
#
# This file is part of the Clandestine Forensic Decontaminator FetusForge
# Framework - BlackWidow Memory Management System
#
# Licensed under the MIT License. See LICENSE file in the project root.
# ============================================================================

# ██████████████████████████████████████████████████████████████████████████████████████████
# ██                                                                                      ██
# ██  CLANDESTINE FORENSIC DECONTAMINATOR FETUS FORGE                                     ██
# ██  OPEN SOURCE RELEASE - MIT LICENSE                                                   ██
# ██  CMake Build System - WORLD CONTROLLER FUTURE-PROOFED EDITION                        ██
# ██                                                                                      ██
# ██  "WAKE UP! The future is C++26 and beyond!"                                          ██
# ██                                                                                      ██
# ██  FIRST OPEN-SOURCE RELEASE: 3 January 2026                                           ██
# ██  Pure Original BlackWidow Framework - Exported as FetusForge Decontaminator          ██
# ██                                                                                      ██
# ██████████████████████████████████████████████████████████████████████████████████████████

cmake_minimum_required(VERSION 3.21)

# ═════════════════════════════════════════════════════════════════════════════════════════
# CMAKE POLICIES - FUTURE-PROOF BEHAVIOR
# ═════════════════════════════════════════════════════════════════════════════════════════

if(CMAKE_VERSION VERSION_GREATER_EQUAL "3.28")
    cmake_policy(VERSION 3.28)
elseif(CMAKE_VERSION VERSION_GREATER_EQUAL "3.25")
    cmake_policy(VERSION 3.25)
else()
    cmake_policy(VERSION 3.21)
endif()

# ═════════════════════════════════════════════════════════════════════════════════════════
# PROJECT DEFINITION
# ═════════════════════════════════════════════════════════════════════════════════════════

project(ClandestineForensicDecontaminatorFetusForge
    VERSION 2.1.0
    DESCRIPTION "BlackWidow EVO AI API Cleanser - Legacy Code Decontamination Pipeline (Open Source)"
    HOMEPAGE_URL "https://github.com/ClandestineFetusForge/ClandestineForensicDecontaminatorFetusForge"
    LANGUAGES CXX
)

# ═════════════════════════════════════════════════════════════════════════════════════════
# C++ STANDARD SELECTION
# ═════════════════════════════════════════════════════════════════════════════════════════

set(FORENSIC_FORGE_CXX_STANDARD "17" CACHE STRING "C++ standard to use (17, 20, 23, 26)")
set_property(CACHE FORENSIC_FORGE_CXX_STANDARD PROPERTY STRINGS "17" "20" "23" "26")

if(NOT FORENSIC_FORGE_CXX_STANDARD MATCHES "^(17|20|23|26)$")
    message(FATAL_ERROR "██ INVALID C++ STANDARD: ${FORENSIC_FORGE_CXX_STANDARD}. Use 17, 20, 23, or 26!")
endif()

set(CMAKE_CXX_STANDARD ${FORENSIC_FORGE_CXX_STANDARD})
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ═════════════════════════════════════════════════════════════════════════════════════════
# BUILD OPTIONS
# ═════════════════════════════════════════════════════════════════════════════════════════

option(FORENSIC_FORGE_ENABLE_WARNINGS      "Enable ALL the warnings"                    ON)
option(FORENSIC_FORGE_WARNINGS_AS_ERRORS   "Treat warnings as errors"                   OFF)
option(FORENSIC_FORGE_ENABLE_SANITIZERS    "Enable sanitizers (Debug builds)"           OFF)
option(FORENSIC_FORGE_ENABLE_LTO           "Enable Link-Time Optimization"              OFF)
option(BUILD_TESTS                         "Build test executables"                     ON)
option(BUILD_EXAMPLES                      "Build example executables"                  ON)

set(FORENSIC_FORGE_SANITIZER "none" CACHE STRING "Sanitizer to use (none, asan, ubsan, tsan, msan)")
set_property(CACHE FORENSIC_FORGE_SANITIZER PROPERTY STRINGS "none" "asan" "ubsan" "tsan" "msan" "asan,ubsan")

# ═════════════════════════════════════════════════════════════════════════════════════════
# STARTUP BANNER
# ═════════════════════════════════════════════════════════════════════════════════════════

message(STATUS "")
message(STATUS "╔════════════════════════════════════════════════════════════════════════════════════╗")
message(STATUS "║  🕷️  CLANDESTINE FORENSIC DECONTAMINATOR FETUS FORGE v${PROJECT_VERSION}              ║")
message(STATUS "║  FIRST OPEN-SOURCE RELEASE - MIT LICENSE                                           ║")
message(STATUS "║  🌍 WORLD CONTROLLER STATUS: AWAKE AND NOT BRAINDEAD! 🧠                           ║")
message(STATUS "╚════════════════════════════════════════════════════════════════════════════════════╝")
message(STATUS "")
message(STATUS "██ C++ Standard:     C++${CMAKE_CXX_STANDARD}")
message(STATUS "██ Build Type:       ${CMAKE_BUILD_TYPE}")
message(STATUS "")

# ═════════════════════════════════════════════════════════════════════════════════════════
# COMPILER DETECTION
# ═════════════════════════════════════════════════════════════════════════════════════════

include(CheckCXXCompilerFlag)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU")
    message(STATUS "██ Compiler: GCC ${CMAKE_CXX_COMPILER_VERSION}")
elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    message(STATUS "██ Compiler: Clang ${CMAKE_CXX_COMPILER_VERSION}")
elseif(CMAKE_CXX_COMPILER_ID MATCHES "MSVC")
    message(STATUS "██ Compiler: MSVC ${CMAKE_CXX_COMPILER_VERSION}")
endif()

# ═════════════════════════════════════════════════════════════════════════════════════════
# THREADING SUPPORT
# ═════════════════════════════════════════════════════════════════════════════════════════

find_package(Threads REQUIRED)

# ═════════════════════════════════════════════════════════════════════════════════════════
# COMPILER FLAGS INTERFACE
# ═════════════════════════════════════════════════════════════════════════════════════════

add_library(forensic_forge_compiler_flags INTERFACE)

if(FORENSIC_FORGE_ENABLE_WARNINGS)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(forensic_forge_compiler_flags INTERFACE
            -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion
        )
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "MSVC")
        target_compile_options(forensic_forge_compiler_flags INTERFACE /W4 /permissive-)
    endif()
    
    if(FORENSIC_FORGE_WARNINGS_AS_ERRORS)
        if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
            target_compile_options(forensic_forge_compiler_flags INTERFACE -Werror)
        elseif(CMAKE_CXX_COMPILER_ID MATCHES "MSVC")
            target_compile_options(forensic_forge_compiler_flags INTERFACE /WX)
        endif()
    endif()
endif()

# ═════════════════════════════════════════════════════════════════════════════════════════
# SANITIZER FLAGS
# ═════════════════════════════════════════════════════════════════════════════════════════

add_library(forensic_forge_sanitizer_flags INTERFACE)

if(NOT FORENSIC_FORGE_SANITIZER STREQUAL "none")
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        if(FORENSIC_FORGE_SANITIZER MATCHES "asan")
            target_compile_options(forensic_forge_sanitizer_flags INTERFACE -fsanitize=address -fno-omit-frame-pointer -g)
            target_link_options(forensic_forge_sanitizer_flags INTERFACE -fsanitize=address)
        endif()
        if(FORENSIC_FORGE_SANITIZER MATCHES "ubsan")
            target_compile_options(forensic_forge_sanitizer_flags INTERFACE -fsanitize=undefined -fno-omit-frame-pointer -g)
            target_link_options(forensic_forge_sanitizer_flags INTERFACE -fsanitize=undefined)
        endif()
        if(FORENSIC_FORGE_SANITIZER STREQUAL "tsan")
            target_compile_options(forensic_forge_sanitizer_flags INTERFACE -fsanitize=thread -fno-omit-frame-pointer -g)
            target_link_options(forensic_forge_sanitizer_flags INTERFACE -fsanitize=thread)
        endif()
    endif()
endif()

# ═════════════════════════════════════════════════════════════════════════════════════════
# LTO SUPPORT
# ═════════════════════════════════════════════════════════════════════════════════════════

if(FORENSIC_FORGE_ENABLE_LTO)
    include(CheckIPOSupported)
    check_ipo_supported(RESULT LTO_SUPPORTED)
    if(LTO_SUPPORTED)
        set(CMAKE_INTERPROCEDURAL_OPTIMIZATION ON)
        message(STATUS "██ LTO: ENABLED")
    endif()
endif()

# ═════════════════════════════════════════════════════════════════════════════════════════
# INCLUDE DIRECTORIES
# ═════════════════════════════════════════════════════════════════════════════════════════

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# ═════════════════════════════════════════════════════════════════════════════════════════
# CONFIG HEADER GENERATION (if template exists)
# ═════════════════════════════════════════════════════════════════════════════════════════

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/ForensicForgeConfig.hpp.in")
    configure_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/ForensicForgeConfig.hpp.in"
        "${CMAKE_CURRENT_BINARY_DIR}/ForensicForgeConfig.hpp"
        @ONLY
    )
    include_directories(${CMAKE_CURRENT_BINARY_DIR})
endif()

# ═════════════════════════════════════════════════════════════════════════════════════════
# MAIN EXECUTABLE (framework demo from src/main.cpp)
# ═════════════════════════════════════════════════════════════════════════════════════════

add_executable(blackwidow_demo
    ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp
)

target_link_libraries(blackwidow_demo
    PRIVATE 
        Threads::Threads
        forensic_forge_compiler_flags
        forensic_forge_sanitizer_flags
)

target_compile_definitions(blackwidow_demo
    PRIVATE
        FORENSIC_FORGE_VERSION="${PROJECT_VERSION}"
        CLEANAI_FEUTUSFORGE_ENABLED=1
)

# ═════════════════════════════════════════════════════════════════════════════════════════
# DECONTAMINATOR TEST EXECUTABLE
# ═════════════════════════════════════════════════════════════════════════════════════════

add_executable(test_decontaminator
    ${CMAKE_CURRENT_SOURCE_DIR}/src/test_clandestine_decontaminator.cpp
)

target_link_libraries(test_decontaminator
    PRIVATE 
        Threads::Threads
        forensic_forge_compiler_flags
        forensic_forge_sanitizer_flags
)

# ═════════════════════════════════════════════════════════════════════════════════════════
# HELPER FUNCTION FOR EXAMPLE EXECUTABLES
# ═════════════════════════════════════════════════════════════════════════════════════════

function(forensic_forge_add_example TARGET_NAME SOURCE_FILE)
    add_executable(${TARGET_NAME} ${SOURCE_FILE})
    target_link_libraries(${TARGET_NAME} 
        PRIVATE 
            Threads::Threads
            forensic_forge_compiler_flags
            forensic_forge_sanitizer_flags
    )
endfunction()

# ═════════════════════════════════════════════════════════════════════════════════════════
# EXAMPLES
# ═════════════════════════════════════════════════════════════════════════════════════════

if(BUILD_EXAMPLES)
    message(STATUS "██ Building examples")
    
    forensic_forge_add_example(example_01_basic_allocation 
        ${CMAKE_CURRENT_SOURCE_DIR}/examples/01_basic_allocation.cpp)
    forensic_forge_add_example(example_02_array_allocations 
        ${CMAKE_CURRENT_SOURCE_DIR}/examples/02_array_allocations.cpp)
    forensic_forge_add_example(example_03_namespace_isolation 
        ${CMAKE_CURRENT_SOURCE_DIR}/examples/03_namespace_isolation.cpp)
    forensic_forge_add_example(example_04_stl_integration 
        ${CMAKE_CURRENT_SOURCE_DIR}/examples/04_stl_integration.cpp)
    forensic_forge_add_example(example_05_global_access_handler 
        ${CMAKE_CURRENT_SOURCE_DIR}/examples/05_global_access_handler.cpp)
    forensic_forge_add_example(example_06_thread_safety 
        ${CMAKE_CURRENT_SOURCE_DIR}/examples/06_thread_safety.cpp)
    
    # Custom target to run all examples
    add_custom_target(run_examples
        COMMAND ${CMAKE_COMMAND} -E echo "═══════════════════════════════════════════════════"
        COMMAND ${CMAKE_COMMAND} -E echo "Running Example 01: Basic Allocation"
        COMMAND ${CMAKE_COMMAND} -E echo "═══════════════════════════════════════════════════"
        COMMAND $<TARGET_FILE:example_01_basic_allocation>
        COMMAND ${CMAKE_COMMAND} -E echo ""
        COMMAND ${CMAKE_COMMAND} -E echo "═══════════════════════════════════════════════════"
        COMMAND ${CMAKE_COMMAND} -E echo "Running Example 02: Array Allocations"
        COMMAND ${CMAKE_COMMAND} -E echo "═══════════════════════════════════════════════════"
        COMMAND $<TARGET_FILE:example_02_array_allocations>
        COMMAND ${CMAKE_COMMAND} -E echo ""
        COMMAND ${CMAKE_COMMAND} -E echo "═══════════════════════════════════════════════════"
        COMMAND ${CMAKE_COMMAND} -E echo "Running Example 03: Namespace Isolation"
        COMMAND ${CMAKE_COMMAND} -E echo "═══════════════════════════════════════════════════"
        COMMAND $<TARGET_FILE:example_03_namespace_isolation>
        COMMAND ${CMAKE_COMMAND} -E echo ""
        COMMAND ${CMAKE_COMMAND} -E echo "═══════════════════════════════════════════════════"
        COMMAND ${CMAKE_COMMAND} -E echo "Running Example 04: STL Integration"
        COMMAND ${CMAKE_COMMAND} -E echo "═══════════════════════════════════════════════════"
        COMMAND $<TARGET_FILE:example_04_stl_integration>
        COMMAND ${CMAKE_COMMAND} -E echo ""
        COMMAND ${CMAKE_COMMAND} -E echo "═══════════════════════════════════════════════════"
        COMMAND ${CMAKE_COMMAND} -E echo "Running Example 05: Global Access Handler"
        COMMAND ${CMAKE_COMMAND} -E echo "═══════════════════════════════════════════════════"
        COMMAND $<TARGET_FILE:example_05_global_access_handler>
        COMMAND ${CMAKE_COMMAND} -E echo ""
        COMMAND ${CMAKE_COMMAND} -E echo "═══════════════════════════════════════════════════"
        COMMAND ${CMAKE_COMMAND} -E echo "Running Example 06: Thread Safety"
        COMMAND ${CMAKE_COMMAND} -E echo "═══════════════════════════════════════════════════"
        COMMAND $<TARGET_FILE:example_06_thread_safety>
        DEPENDS 
            example_01_basic_allocation
            example_02_array_allocations
            example_03_namespace_isolation
            example_04_stl_integration
            example_05_global_access_handler
            example_06_thread_safety
    )
endif()

# ═════════════════════════════════════════════════════════════════════════════════════════
# HELPER FUNCTION FOR TEST EXECUTABLES
# ═════════════════════════════════════════════════════════════════════════════════════════

function(forensic_forge_add_test TARGET_NAME SOURCE_FILE)
    add_executable(${TARGET_NAME} ${SOURCE_FILE})
    target_link_libraries(${TARGET_NAME} 
        PRIVATE 
            Threads::Threads
            forensic_forge_compiler_flags
            forensic_forge_sanitizer_flags
    )
    add_test(NAME ${TARGET_NAME} COMMAND ${TARGET_NAME})
endfunction()

# ═════════════════════════════════════════════════════════════════════════════════════════
# TEST EXECUTABLES
# ═════════════════════════════════════════════════════════════════════════════════════════

if(BUILD_TESTS)
    include(CTest)
    enable_testing()
    message(STATUS "██ Building tests")
    
    # Tests from tests/ directory
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_basic_allocation.cpp")
        forensic_forge_add_test(test_basic_allocation ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_basic_allocation.cpp)
    endif()
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_array_allocation.cpp")
        forensic_forge_add_test(test_array_allocation ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_array_allocation.cpp)
    endif()
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_namespace_isolation.cpp")
        forensic_forge_add_test(test_namespace_isolation ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_namespace_isolation.cpp)
    endif()
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_global_access.cpp")
        forensic_forge_add_test(test_global_access ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_global_access.cpp)
    endif()
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_leak_detection.cpp")
        forensic_forge_add_test(test_leak_detection ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_leak_detection.cpp)
    endif()
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_statistics.cpp")
        forensic_forge_add_test(test_statistics ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_statistics.cpp)
    endif()
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_stl_integration.cpp")
        forensic_forge_add_test(test_stl_integration ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_stl_integration.cpp)
    endif()
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_thread_safety.cpp")
        forensic_forge_add_test(test_thread_safety ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_thread_safety.cpp)
    endif()
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_clandestine_decontaminator.cpp")
        forensic_forge_add_test(test_clandestine_decontaminator_suite ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_clandestine_decontaminator.cpp)
    endif()
    
    add_custom_target(run_tests
        COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
        DEPENDS test_decontaminator
    )
endif()

# ═════════════════════════════════════════════════════════════════════════════════════════
# INSTALLATION
# ═════════════════════════════════════════════════════════════════════════════════════════

include(GNUInstallDirs)

install(TARGETS blackwidow_demo test_decontaminator RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/forensic_forge)

# ═════════════════════════════════════════════════════════════════════════════════════════
# FINAL SUMMARY
# ═════════════════════════════════════════════════════════════════════════════════════════

message(STATUS "")
message(STATUS "╔════════════════════════════════════════════════════════════════════════════════════╗")
message(STATUS "║  BUILD CONFIGURATION COMPLETE                                                      ║")
message(STATUS "╠════════════════════════════════════════════════════════════════════════════════════╣")
message(STATUS "║  Quick Start:                                                                      ║")
message(STATUS "║    mkdir build && cd build                                                         ║")
message(STATUS "║    cmake ..                                                                        ║")
message(STATUS "║    cmake --build . -j\$(nproc)                                                      ║")
message(STATUS "║    ./blackwidow_demo                                                               ║")
message(STATUS "║    ./test_decontaminator                                                           ║")
message(STATUS "║    cmake --build . --target run_examples                                           ║")
message(STATUS "║    ctest --output-on-failure                                                       ║")
message(STATUS "╠════════════════════════════════════════════════════════════════════════════════════╣")
message(STATUS "║  🌍 The World Controller is watching. Code wisely. 🧠                              ║")
message(STATUS "╚════════════════════════════════════════════════════════════════════════════════════╝")
message(STATUS "")
