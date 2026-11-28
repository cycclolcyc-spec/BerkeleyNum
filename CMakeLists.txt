cmake_minimum_required(VERSION 3.22)
project(BerkeleyNum VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(BerkeleyNum INTERFACE)
target_include_directories(BerkeleyNum INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:include>
)

find_package(OpenMP)
if(OpenMP_CXX_FOUND)
    target_link_libraries(BerkeleyNum INTERFACE OpenMP::OpenMP_CXX)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(BerkeleyNum INTERFACE -O3 -march=native -Wall -Wextra)
elseif(MSVC)
    target_compile_options(BerkeleyNum INTERFACE /O2 /arch:AVX2 /std:c++latest)
endif()

# C ABI Shared Library (berkeley_c.dll / libberkeley_c.so)
add_library(berkeley_c SHARED berkeley_c.cpp)
target_link_libraries(berkeley_c PRIVATE BerkeleyNum)

option(BERKELEY_BUILD_TESTS "Build BerkeleyNum verification and benchmark suite" ON)
if(BERKELEY_BUILD_TESTS)
    add_executable(test_release test_release.cpp)
    target_link_libraries(test_release PRIVATE BerkeleyNum berkeley_c)
endif()

