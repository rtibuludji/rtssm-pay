cmake_minimum_required(VERSION 3.30.3)
project(rtssmpay_project
    VERSION 1.0.0
    LANGUAGES CXX 
    DESCRIPTION "RTSSM-PAY AES/TR-31 Payment Software Security Module for Financial Testing")

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

string(TOLOWER ${PROJECT_NAME} PROJECT_NAME_LOWERCASE)
string(TOUPPER ${PROJECT_NAME} PROJECT_NAME_UPPERCASE)

#
# Prevent building in the source directory
#
if(PROJECT_SOURCE_DIR STREQUAL PROJECT_BINARY_DIR)
    message(FATAL_ERROR "In-source builds not allowed. Please make a new directory (called a build directory) and run CMake from there.")
endif()

#
# C++20 modules prerequisites
#
if(NOT CMAKE_GENERATOR MATCHES "^Ninja|^Visual Studio")
    message(FATAL_ERROR "C++20 modules need the Ninja (>= 1.11) or Visual Studio generator, got '${CMAKE_GENERATOR}'.")
endif()
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 14)
    message(FATAL_ERROR "C++20 modules need GCC >= 14, found ${CMAKE_CXX_COMPILER_VERSION}.")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

#

# Options shared by the whole monorepo
#
option(RTSSM_WARNINGS_AS_ERRORS "Treat compiler warnings as errors."                                     ON)
option(RTSSM_ENABLE_LTO         "Enable Interprocedural Optimization (LTO) for non-Debug builds."        ON)
option(RTSSM_ENABLE_CLANG_TIDY  "Enable clang-tidy (needs Clang; GCC module BMIs are unreadable to it)." OFF)
option(RTSSM_ENABLE_CPPCHECK    "Enable Cppcheck (module support is still partial)."                     OFF)
 
# include(CTest) # defines BUILD_TESTING (ON by default) and calls enable_testing()
include(GNUInstallDirs)
include(CompilerWarnings)
include(InterproceduralOptimization)
# include(StaticAnalyzers)
 
message(STATUS "Configuring ${PROJECT_NAME} v${PROJECT_VERSION} [${CMAKE_BUILD_TYPE}] with ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
 
# Order matters: the library first, then its consumers.
#add_subdirectory(rtssmpay)
add_subdirectory(rtssmpay_host)
add_subdirectory(rtssmpay_console)