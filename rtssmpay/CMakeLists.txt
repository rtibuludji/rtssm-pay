cmake_minimum_required(VERSION 3.30.3)
project(rtssmpay
    VERSION 1.0.0
    LANGUAGES CXX 
    DESCRIPTION "rtssmpay library")

include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/SourcesAndModules.cmake)

string(TOLOWER ${PROJECT_NAME} PROJECT_NAME_LOWERCASE)
string(TOUPPER ${PROJECT_NAME} PROJECT_NAME_UPPERCASE)

#
# Prevent building in the source directory
#
if(PROJECT_SOURCE_DIR STREQUAL PROJECT_BINARY_DIR)
    message(FATAL_ERROR "In-source builds not allowed. Please make a new directory (called a build directory) and run CMake from there.")
endif()

#
# Library target (static by default, shared if BUILD_SHARED_LIBS=ON)
#
add_library(${PROJECT_NAME})
add_library(${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

if(RTSSMPAY_SOURCES)
    target_sources(${PROJECT_NAME} PRIVATE ${RTSSMPAY_SOURCES})
endif()
if(RTSSMPAY_MODULES)
    target_sources(${PROJECT_NAME}
        PUBLIC
            FILE_SET modules TYPE CXX_MODULES
            BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/modules
            FILES ${RTSSMPAY_MODULES})
endif()

target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_20)
target_compile_definitions(${PROJECT_NAME} PRIVATE RTSSMPAY_VERSION="${PROJECT_VERSION}")
set_target_properties(${PROJECT_NAME} PROPERTIES CXX_EXTENSIONS OFF)

rtssm_set_project_warnings(${PROJECT_NAME})
rtssm_enable_lto(${PROJECT_NAME})
#rtssm_enable_static_analysis(${PROJECT_NAME})

#
# Tests
#
if(BUILD_TESTING)
    add_subdirectory(test)
endif()

#
# Install (module interfaces are installed so other projects can `import rtssmpay;`)
#
install(TARGETS ${PROJECT_NAME}
    EXPORT ${PROJECT_NAME}Targets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    FILE_SET modules DESTINATION ${CMAKE_INSTALL_LIBDIR}/cxx/${PROJECT_NAME})
install(EXPORT ${PROJECT_NAME}Targets
    NAMESPACE ${PROJECT_NAME}::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
    CXX_MODULES_DIRECTORY cxx)
