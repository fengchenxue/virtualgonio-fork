#----------------------------------------------------------------------
#-- Compile modules ---------------------------------------------------
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../third_party)
add_subdirectory(modules)

#----------------------------------------------------------------------
#-- From input distribution to generated surface ----------------------
add_executable(distrib_to_surface distribution_to_surface.cpp)
target_include_directories(distrib_to_surface PRIVATE ${CMAKE_SOURCE_DIR}/third_party/)
target_link_libraries(distrib_to_surface PRIVATE GonioLib SurfaceGenLib)

#----------------------------------------------------------------------
#-- From distribution to mesured bsdfs --------------------------------
add_executable(virtual_gonio virtual_gonio.cpp)
target_include_directories(virtual_gonio PRIVATE ${CMAKE_BINARY_DIR}/src/)
target_link_libraries(virtual_gonio PRIVATE GonioLib)

#- Copy embree3.dll tbb.dll to built target directory
if(WIN32)
    set(embree_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../third_party/embree)
    add_custom_command(
        TARGET virtual_gonio POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${embree_DIR}/bin/embree3.dll $<TARGET_FILE_DIR:virtual_gonio>
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${embree_DIR}/bin/tbb.dll $<TARGET_FILE_DIR:virtual_gonio>
    )
endif()

#----------------------------------------------------------------------
#-- From measures to plot ---------------------------------------------
add_executable(plot_scattering plot_scattering.cpp)
target_include_directories(plot_scattering PRIVATE ${CMAKE_SOURCE_DIR}/third_party/ ${CMAKE_BINARY_DIR}/src/)
target_link_libraries(plot_scattering PRIVATE GonioLib )

#----------------------------------------------------------------------
#-- From measures to plot ---------------------------------------------
add_executable(tekari_converter tekari_converter.cpp)
target_include_directories(tekari_converter PRIVATE ${CMAKE_SOURCE_DIR}/third_party/ ${CMAKE_BINARY_DIR}/src/)
target_link_libraries(tekari_converter PRIVATE GonioLib )

#----------------------------------------------------------------------
#-- From measures to plot ---------------------------------------------
add_executable(plot_slope_distribution plot_slope_distribution.cpp)
target_include_directories(plot_slope_distribution PRIVATE ${CMAKE_SOURCE_DIR}/third_party/ ${CMAKE_BINARY_DIR}/src/)
target_link_libraries(plot_slope_distribution PRIVATE GonioLib )

#----------------------------------------------------------------------
#-- Path to ior ressources --------------------------------------------
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/module_internal.hpp.in
    ${CMAKE_BINARY_DIR}/src/module_internal.hpp
    @ONLY
)
