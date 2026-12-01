#
# Usage: rtssm_enable_lto(<target>)
#
# Enables IPO/LTO for every configuration except Debug, only if the toolchain supports it.
#
include_guard(GLOBAL)
include(CheckIPOSupported)

function(rtssm_enable_lto target)
    if(NOT RTSSM_ENABLE_LTO OR NOT TARGET ${target})
        return()
    endif()

    # check_ipo_supported() compiles a test project, so do it only once.
    if(NOT DEFINED CACHE{RTSSM_IPO_SUPPORTED})
        check_ipo_supported(RESULT ipo_ok OUTPUT ipo_msg LANGUAGES CXX)
        set(RTSSM_IPO_SUPPORTED ${ipo_ok} CACHE INTERNAL "Toolchain supports IPO/LTO")
        if(NOT ipo_ok)
            message(WARNING "IPO/LTO is not supported: ${ipo_msg}")
        endif()
    endif()

    if(RTSSM_IPO_SUPPORTED)
        foreach(cfg RELEASE RELWITHDEBINFO MINSIZEREL)
            set_property(TARGET ${target} PROPERTY INTERPROCEDURAL_OPTIMIZATION_${cfg} ON)
        endforeach()
    endif()
endfunction()
