#----------------------------------------------------------------------
#----------------------------------------------------------------------
cmake_minimum_required(VERSION 3.20)
project(VirtualGonio VERSION 1.1)

#----------------------------------------------------------------------
#-- Create CMake directories ------------------------------------------
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

#----------------------------------------------------------------------
#-- CMake set C++ standard (c++11) ------------------------------------
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

#----------------------------------------------------------------------
#-- Output CMake informations -----------------------------------------
message("Generated with config types: ${CMAKE_CONFIGURATION_TYPES}")

#----------------------------------------------------------------------
#-- Compile sources ---------------------------------------------------
add_subdirectory(src)

#----------------------------------------------------------------------
#-- Setup scripts -----------------------------------------------------
add_subdirectory(scripts)
