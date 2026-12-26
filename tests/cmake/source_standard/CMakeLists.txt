cmake_minimum_required(VERSION 3.13)
project(xege_standard_contract LANGUAGES CXX)

if(DEFINED EGE_EXPECTED_POINTER_SIZE AND NOT CMAKE_SIZEOF_VOID_P EQUAL EGE_EXPECTED_POINTER_SIZE)
    message(FATAL_ERROR
        "Target mismatch: expected ${EGE_EXPECTED_POINTER_SIZE}-byte pointers, got ${CMAKE_SIZEOF_VOID_P}")
endif()

# A legacy parent must neither lower XEGE's standard nor inherit it.
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_OBJCXX_STANDARD 14)
set(EGE_ENABLE_CPP17 OFF)
set(EGE_ENABLE_CAMERA_CAPTURE OFF)
add_subdirectory(../../.. xege)

get_target_property(cxx xege CXX_STANDARD)
get_target_property(objcxx xege OBJCXX_STANDARD)
get_target_property(features xege INTERFACE_COMPILE_FEATURES)
if(NOT cxx STREQUAL "17" OR (APPLE AND NOT objcxx STREQUAL "17"))
    message(FATAL_ERROR "Expected XEGE to use C++17, got CXX=${cxx}, OBJCXX=${objcxx}")
endif()
if(cxx_std_17 IN_LIST features)
    message(FATAL_ERROR "XEGE propagated its C++17 requirement to the caller")
endif()
