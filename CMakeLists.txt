cmake_minimum_required(VERSION 3.21)
project(SkinShiftLogCleaner VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Static runtime — no MSVC redistributable dependency
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

add_library(SkinShiftLogCleaner SHARED src/main.cpp)
target_link_libraries(SkinShiftLogCleaner PRIVATE Shell32 Ole32)
set_target_properties(SkinShiftLogCleaner PROPERTIES
    OUTPUT_NAME "SkinShiftLogCleaner"
    PREFIX ""
)
