cmake_minimum_required(VERSION 3.30.3)
project(rtssmpay_console
    VERSION 1.0.0
    LANGUAGES CXX
    DESCRIPTION "RTSSM-PAY console application")

if(PROJECT_SOURCE_DIR STREQUAL PROJECT_BINARY_DIR)
    message(FATAL_ERROR "In-source builds not allowed. Please make a new directory (called a build directory) and run CMake from there.")
endif()

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 14)
    message(FATAL_ERROR "rtssmpay_console requires GCC >= 14")
endif()

string(TOLOWER ${PROJECT_NAME} PROJECT_NAME_LOWERCASE)
string(TOUPPER ${PROJECT_NAME} PROJECT_NAME_UPPERCASE)


list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

option(RTSSM_WARNINGS_AS_ERRORS "Treat compiler warnings as errors." ON)
option(RTSSM_ENABLE_LTO "Enable Interprocedural Optimization (LTO) for non-Debug builds." ON)

include(CompilerWarnings)
include(InterproceduralOptimization)
include(SourcesAndHeaders)

if(NOT RTSSMPAY_CONSOLE_MAIN)
    message(FATAL_ERROR "RTSSMPAY_CONSOLE_MAIN is empty")
endif()

#
# Add version header
#
string(TIMESTAMP PROJECT_BUILD_DATE "%Y-%m-%d %H:%M:%S UTC" UTC)

configure_file(
  ${CMAKE_CURRENT_LIST_DIR}/cmake/version.hpp.in
  ${PROJECT_SOURCE_DIR}/include/version.hpp
  @ONLY
)



add_executable(rtssmpay_console
    ${RTSSMPAY_CONSOLE_MAIN}
    ${RTSSMPAY_CONSOLE_SOURCES}
    ${RTSSMPAY_CONSOLE_HEADERS})
target_compile_features(rtssmpay_console PUBLIC cxx_std_20)
set_target_properties(rtssmpay_console PROPERTIES CXX_EXTENSIONS OFF)

target_include_directories(rtssmpay_console
    PRIVATE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)

rtssm_set_project_warnings(rtssmpay_console)
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(rtssmpay_console PRIVATE
        -Wno-error=shadow
        -Wno-error=format-nonliteral
        -Wno-error=useless-cast
        -Wno-error=overloaded-virtual)
endif()

rtssm_enable_lto(rtssmpay_console)

install(TARGETS rtssmpay_console RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
