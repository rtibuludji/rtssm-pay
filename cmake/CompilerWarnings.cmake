#
# from: https://github.com/cpp-best-practices/cppbestpractices/blob/master/02-Use_the_Tools_Available.md
#
# Usage: rtssm_set_project_warnings(<target> [INTERFACE_ONLY])
#
# Warnings are applied PRIVATE (INTERFACE for header-only targets) so that
# -Werror / /WX never leaks into the targets that consume a library.
#
include_guard(GLOBAL)

function(rtssm_set_project_warnings target)
    cmake_parse_arguments(ARG "INTERFACE_ONLY" "" "" ${ARGN})

    if(NOT TARGET ${target})
        message(AUTHOR_WARNING "${target} is not a target, thus no compiler warnings were added.")
        return()
    endif()

    set(MSVC_WARNINGS
        /W4     # Baseline reasonable warnings
        /w14242 # 'identifier': conversion from 'type1' to 'type1', possible loss of data
        /w14254 # 'operator': conversion from 'type1:field_bits' to 'type2:field_bits', possible loss of data
        /w14263 # 'function': member function does not override any base class virtual member function
        /w14265 # 'classname': class has virtual functions, but destructor is not virtual
        /w14287 # 'operator': unsigned/negative constant mismatch
        /we4289 # nonstandard extension used: loop control variable used outside the for-loop scope
        /w14296 # 'operator': expression is always 'boolean_value'
        /w14311 # 'variable': pointer truncation from 'type1' to 'type2'
        /w14545 # expression before comma evaluates to a function which is missing an argument list
        /w14546 # function call before comma missing argument list
        /w14547 # 'operator': operator before comma has no effect; expected operator with side-effect
        /w14549 # 'operator': operator before comma has no effect; did you intend 'operator'?
        /w14555 # expression has no effect; expected expression with side-effect
        /w14619 # pragma warning: there is no warning number 'number'
        /w14640 # Enable warning on thread un-safe static member initialization
        /w14826 # Conversion from 'type1' to 'type_2' is sign-extended
        /w14905 # wide string literal cast to 'LPSTR'
        /w14906 # string literal cast to 'LPWSTR'
        /w14928 # illegal copy-initialization; more than one user-defined conversion
        /permissive- # standards conformance mode for MSVC compiler
    )

    set(CLANG_WARNINGS
        -Wall
        -Wextra
        -Wshadow             # a declaration shadows one from a parent context
        -Wcast-align         # potential performance problem casts
        -Wunused             # anything being unused
        -Woverloaded-virtual # overload (not override) of a virtual function
        -Wpedantic           # non-standard C++
        -Wconversion         # type conversions that may lose data
        -Wsign-conversion    # sign conversions
        -Wnull-dereference   # null dereference detected
        -Wdouble-promotion   # float implicitly promoted to double
        -Wformat=2           # security issues around printf-like functions
        -Wimplicit-fallthrough
    )

    set(GCC_WARNINGS
        ${CLANG_WARNINGS}
        -Wmisleading-indentation # indentation implies blocks where blocks do not exist
        -Wduplicated-cond        # duplicated conditions in if / else chain
        -Wduplicated-branches    # duplicated code in if / else branches
        -Wlogical-op             # logical operations used where bitwise were probably wanted
        -Wuseless-cast           # cast to the same type
    )

    if(RTSSM_WARNINGS_AS_ERRORS)
        list(APPEND MSVC_WARNINGS  /WX)
        list(APPEND CLANG_WARNINGS -Werror)
        list(APPEND GCC_WARNINGS   -Werror)
    endif()

    if(MSVC)
        set(PROJECT_WARNINGS ${MSVC_WARNINGS})
    elseif(CMAKE_CXX_COMPILER_ID MATCHES ".*Clang")
        set(PROJECT_WARNINGS ${CLANG_WARNINGS})
    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        set(PROJECT_WARNINGS ${GCC_WARNINGS})
    else()
        message(AUTHOR_WARNING "No compiler warnings set for '${CMAKE_CXX_COMPILER_ID}' compiler.")
        return()
    endif()

    if(ARG_INTERFACE_ONLY)
        target_compile_options(${target} INTERFACE ${PROJECT_WARNINGS})
    else()
        target_compile_options(${target} PRIVATE ${PROJECT_WARNINGS})
    endif()
endfunction()
