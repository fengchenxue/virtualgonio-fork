#----------------------------------------------------------------------
#-- Creating data folders ---------------------------------------------
if(NOT EXISTS "${CMAKE_SOURCE_DIR}/data/")
    file(MAKE_DIRECTORY "${CMAKE_SOURCE_DIR}/data/")
endif()

#----------------------------------------------------------------------
#-- Prepare Python Scripts --------------------------------------------


#- First we generate the python config file "workflow_setup.py"
if(WIN32 AND MSVC)
    set(EXEC_GEN_SURFACE  ${CMAKE_BINARY_DIR}/src/Release/distrib_to_surface.exe)
    set(EXEC_VIRTUAL_GONIO   ${CMAKE_BINARY_DIR}/src/Release/virtual_gonio.exe)
    set(EXEC_PLOT_SCATTERING ${CMAKE_BINARY_DIR}/src/Release/plot_scattering.exe)
    set(EXEC_PLOT_SLOPE_DISTRIBUTION ${CMAKE_BINARY_DIR}/src/Release/plot_slope_distribution.exe)
    set(EXEC_TEKARI_CONVERTER ${CMAKE_BINARY_DIR}/src/Release/tekari_converter.exe)
elseif(UNIX)
    set(EXEC_GEN_SURFACE  ${CMAKE_BINARY_DIR}/src/distrib_to_surface)
    set(EXEC_VIRTUAL_GONIO   ${CMAKE_BINARY_DIR}/src/virtual_gonio)
    set(EXEC_PLOT_SCATTERING ${CMAKE_BINARY_DIR}/src/plot_scattering)
    set(EXEC_PLOT_SLOPE_DISTRIBUTION ${CMAKE_BINARY_DIR}/src/plot_slope_distribution)
    set(EXEC_TEKARI_CONVERTER ${CMAKE_BINARY_DIR}/src/tekari_converter)
endif()

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/python/workflow_default_parameters.py.in
    ${CMAKE_CURRENT_SOURCE_DIR}/python/workflow_config.py
    @ONLY
)