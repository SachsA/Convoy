cmake_minimum_required(VERSION 3.23)
project(Convoy
    VERSION     0.1.0
    LANGUAGES   CXX
    DESCRIPTION "A small HLA federation of simulated ground vehicles"
)

# ---------------------------------------------------------------- options
option(CONVOY_BUILD_TESTS        "Build the unit tests"               ON)
option(CONVOY_WARNINGS_AS_ERRORS "Treat compiler warnings as errors"  ON)

# ---------------------------------------------------------------- defaults
set(CMAKE_CXX_STANDARD          20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS        OFF)

# Warnings for our own targets only: link convoy::warnings privately.
add_library(convoy_warnings INTERFACE)
add_library(convoy::warnings ALIAS convoy_warnings)
target_compile_options(convoy_warnings INTERFACE
    -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Wnon-virtual-dtor
    $<$<BOOL:${CONVOY_WARNINGS_AS_ERRORS}>:-Werror>
)

# ---------------------------------------------------------------- deps
find_package(OpenRTI CONFIG REQUIRED)

if(CONVOY_BUILD_TESTS)
    enable_testing()
    find_package(GTest CONFIG REQUIRED)
    include(GoogleTest)
endif()

# ---------------------------------------------------------------- targets
add_subdirectory(libs/hlacore)
add_subdirectory(apps/rti-info)
