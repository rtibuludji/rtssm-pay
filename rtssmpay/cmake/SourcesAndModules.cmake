# Module interface units (primary interfaces and partitions) live in modules/,
# implementation units live in src/.
file(GLOB_RECURSE RTSSMPAY_MODULES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/modules/*.cppm")
file(GLOB_RECURSE RTSSMPAY_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

