cmake_minimum_required(VERSION 3.20)
project(lib_virtual_gonio)

set(SRCS
#------------------------------------
    src/BSDFs/Mirror.cpp
    src/BSDFs/Conductor.cpp
    src/BSDFs/Diffuse.cpp
    src/BSDFs/Dielectric.cpp
    src/BSDFs/RoughMirror.cpp
    src/BSDFs/RoughDiffuse.cpp
    src/BSDFs/RoughConductor.cpp
    src/BSDFs/RoughDielectric.cpp
#------------------------------------
    src/NDFs/Beckmann.cpp
    src/NDFs/GGX.cpp
    src/NDFs/StudentT.cpp
    src/NDFs/PiecewiseLinear.cpp
#------------------------------------
    src/EmbreeHelpers/EmbreeHelpers.cpp
#------------------------------------
    src/Sensor/GonioSensor.cpp
)

set(embree_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../../third_party/embree)
find_package(embree 3.0 REQUIRED)

add_library(tbb SHARED IMPORTED)

if(WIN32) #-----------------------------------------------------------------------------------------------
    set_target_properties( tbb  PROPERTIES 
        IMPORTED_LOCATION  ${embree_DIR}/bin/tbb.dll                   
        IMPORTED_IMPLIB    ${embree_DIR}/lib/tbb.lib                           
    )
elseif(UNIX AND NOT APPLE) #------------------------------------------------------------------------------
    set_target_properties( tbb PROPERTIES IMPORTED_LOCATION ${embree_DIR}/lib/libtbb.so.2 )
else() #--------------------------------------------------------------------------------------------------
    message("We don't support others platforms yet")
endif() #-------------------------------------------------------------------------------------------------


add_library(GonioLib ${SRCS})
target_include_directories(GonioLib PUBLIC include ${CMAKE_SOURCE_DIR}/third_party/ ${EMBREE_INCLUDE_DIRS})
target_link_libraries(GonioLib PUBLIC ${EMBREE_LIBRARIES} tbb )

set_target_properties(GonioLib PROPERTIES FOLDER Module_GonioLib)
