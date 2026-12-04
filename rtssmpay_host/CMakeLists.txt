cmake_minimum_required(VERSION 3.30.3)
project(rtssmpay_host
    VERSION 1.0.0
    LANGUAGES CXX 
    DESCRIPTION "RTSSM-PAY host application")

if(PROJECT_SOURCE_DIR STREQUAL PROJECT_BINARY_DIR)
    message(FATAL_ERROR "In-source builds not allowed. Please make a new directory (called a build directory) and run CMake from there.")
endif()

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 14)
    message(FATAL_ERROR "rtssmpay requires GCC >= 14")
endif()

string(TOLOWER ${PROJECT_NAME} PROJECT_NAME_LOWERCASE)
string(TOUPPER ${PROJECT_NAME} PROJECT_NAME_UPPERCASE)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

#
# dependency libraries through FetchContent
#
find_package(Threads REQUIRED)
include(FetchContent)

# ---- toml++ ----
FetchContent_Declare(
  tomlplusplus
  GIT_REPOSITORY https://github.com/marzer/tomlplusplus.git
  GIT_TAG        v3.4.0
  GIT_SHALLOW    TRUE
)

# ---- spdlog ----
set(SPDLOG_USE_STD_FORMAT ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.15.0 # Check GitHub for the latest release tag
)
FetchContent_MakeAvailable(spdlog)

# ---- standalone asio ----
# Asio ships no CMakeLists.txt, so we only fetch it and define our own target.
FetchContent_Declare(
    asio
    GIT_REPOSITORY https://github.com/chriskohlhoff/asio.git
    GIT_TAG        asio-1-30-2      # pin a tag; verify the latest stable
    GIT_SHALLOW    TRUE
)


FetchContent_MakeAvailable(tomlplusplus spdlog asio)

if(NOT TARGET asio::asio)
    add_library(asio INTERFACE)
    add_library(asio::asio ALIAS asio)
    target_include_directories(asio SYSTEM INTERFACE ${asio_SOURCE_DIR}/asio/include)
    target_compile_definitions(asio INTERFACE ASIO_STANDALONE)
    target_link_libraries(asio INTERFACE Threads::Threads)
endif()


#
#
#
option(RTSSM_WARNINGS_AS_ERRORS "Treat compiler warnings as errors." ON)
option(RTSSM_ENABLE_LTO "Enable Interprocedural Optimization (LTO) for non-Debug builds." ON)

include(CompilerWarnings)
include(InterproceduralOptimization)
include(SourcesAndHeaders)

if(NOT RTSSMPAY_HOST_MAIN)
    message(FATAL_ERROR "RTSSMPAY_HOST_MAIN is empty")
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

#
# ${PROJECT_NAME}_core: everything except main(), so tests can link against it.
#

add_library(${PROJECT_NAME}_core STATIC)
if(RTSSMPAY_HOST_SOURCES)
    target_sources(${PROJECT_NAME}_core PRIVATE ${RTSSMPAY_HOST_SOURCES})

    target_include_directories(${PROJECT_NAME}_core
        PUBLIC
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)

    #target_link_libraries(${PROJECT_NAME}_core PUBLIC rtssmpay::rtssmpay)
    target_compile_features(${PROJECT_NAME}_core PUBLIC cxx_std_20)
    set_target_properties(${PROJECT_NAME}_core PROPERTIES CXX_EXTENSIONS OFF)

    target_link_libraries(${PROJECT_NAME}_core
        PUBLIC
            tomlplusplus::tomlplusplus
            spdlog::spdlog
            asio::asio
            # rtssmpay::rtssmpay
    )    
endif()


#
# Executable
#
add_executable(${PROJECT_NAME} ${RTSSMPAY_HOST_MAIN})
target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_20)
set_target_properties(${PROJECT_NAME} PROPERTIES CXX_EXTENSIONS OFF)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)

target_link_libraries(${PROJECT_NAME} PRIVATE ${PROJECT_NAME}_core)


rtssm_set_project_warnings(rtssmpay_host)
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(rtssmpay_host PRIVATE
        -Wno-error=shadow
        -Wno-error=format-nonliteral
        -Wno-error=useless-cast
        -Wno-error=overloaded-virtual)
endif()

rtssm_enable_lto(rtssmpay_host)


# foreach(t ${PROJECT_NAME}_core ${PROJECT_NAME})
#     rtssm_set_project_warnings(${t})
#     rtssm_enable_lto(${t})
#     rtssm_enable_static_analysis(${t})
# endforeach()

# if(BUILD_TESTING)
#     add_subdirectory(test)
# endif()

install(TARGETS rtssmpay_host RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
