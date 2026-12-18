cmake_minimum_required(VERSION 3.28)

project(OpenGXT VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
set(CMAKE_COMPILE_WARNING_AS_ERROR ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)

if(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
    set(OPENGXT_PLATFORM macOS)
else()
    set(OPENGXT_PLATFORM "${CMAKE_SYSTEM_NAME}")
endif()

include("CMake/${OPENGXT_PLATFORM}/Compiler.cmake" OPTIONAL RESULT_VARIABLE compilerSettings)

if(NOT compilerSettings)
    message(FATAL_ERROR "No compiler settings are available for ${OPENGXT_PLATFORM}.")
endif()

include(CMake/Module.cmake)

file(GLOB moduleFiles CONFIGURE_DEPENDS OpenGXT.*/CMakeLists.txt)

foreach(moduleFile IN LISTS moduleFiles)
    cmake_path(GET moduleFile PARENT_PATH moduleFolder)
    add_subdirectory("${moduleFolder}")
endforeach()