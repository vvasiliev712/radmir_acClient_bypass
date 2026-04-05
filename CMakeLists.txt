cmake_minimum_required(VERSION 3.23)
project(radmir_acClient_bypass LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

string(REPLACE "/EHsc" "" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
string(REPLACE "/GR" "" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")

add_library(radmir_acClient_bypass SHARED src/main.cpp)

set_target_properties(radmir_acClient_bypass PROPERTIES
        PREFIX ""
        SUFFIX ".asi"
        INTERPROCEDURAL_OPTIMIZATION TRUE
)

target_compile_options(radmir_acClient_bypass PRIVATE
        /O2
        /GR-
        /EHs-
        /EHc-
        /Gw
        /Gy
        /Zc:inline
)

target_link_options(radmir_acClient_bypass PRIVATE
        /OPT:REF
        /OPT:ICF
        /INCREMENTAL:NO
)

target_compile_definitions(radmir_acClient_bypass PRIVATE
        _HAS_EXCEPTIONS=0
        WIN32_LEAN_AND_MEAN
        NOMINMAX
)