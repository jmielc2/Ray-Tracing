# CMakeList.txt : CMake project for Ray-Tracer, include source and define
# project specific logic here.
#

include_directories("include")

file(GLOB_RECURSE SOURCE_FILES "src/*.cpp" "src/*.h")

file(
        DOWNLOAD
        https://github.com/cpm-cmake/CPM.cmake/releases/latest/download/CPM.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/cmake/CPM.cmake
)
include(${CMAKE_CURRENT_BINARY_DIR}/cmake/CPM.cmake)

CPMAddPackage(
        NAME stb
        GITHUB_REPOSITORY nothings/stb
        GIT_TAG 9600522
        DOWNLOAD_ONLY YES
)

# Add source to this project's executable.
add_executable (Ray-Tracer ${SOURCE_FILES})

set_target_properties(Ray-Tracer PROPERTIES
  CXX_STANDARD 23
  CXX_STANDARD_REQUIRED ON
  CXX_EXTENSIONS OFF
)

# Optimization and NDEBUG come from CMake's per-build-type defaults
# (CMAKE_CXX_FLAGS_RELEASE is "-O3 -DNDEBUG" for GCC/Clang, "/O2 /Ob2 /DNDEBUG" for MSVC),
# so only warnings are configured here. Checking the compiler ID instead of the compiler
# path makes this work for /usr/bin/c++, g++, clang++, and cl.exe alike.
if (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
  target_compile_options(Ray-Tracer PRIVATE /W4)
elseif (CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
  target_compile_options(Ray-Tracer PRIVATE
    -Wall -Wextra -Wshadow -Wnon-virtual-dtor -pedantic -Wunused -Wdouble-promotion
    $<$<CXX_COMPILER_ID:Clang,AppleClang>:-Weverything>
  )
endif()

if(stb_ADDED)
  add_library(stb INTERFACE)
  target_include_directories(stb INTERFACE ${stb_SOURCE_DIR})
endif()
target_link_libraries(Ray-Tracer PRIVATE stb)

# TODO: Add tests and install targets if needed.
