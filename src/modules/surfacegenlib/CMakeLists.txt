cmake_minimum_required(VERSION 3.20)
project(lib_surface_generation)

set(SRCS
    Image/Image.cpp
    ImageProcessing/MMorphology/MMorphology.cpp
    Math/GradInt2D/GradInt2D.cpp
    Memory/MemoryChunk.cpp
    Memory/MemoryController.cpp
    Memory/MemoryManager.cpp
    Thread/Thread.cpp
    Thread/Mutex.cpp
)

add_library(SurfaceGenLib ${SRCS})
target_include_directories(SurfaceGenLib PUBLIC .)
set_target_properties(SurfaceGenLib PROPERTIES FOLDER Module_SurfaceGenLib)