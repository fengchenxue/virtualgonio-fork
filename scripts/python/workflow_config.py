#-------------------------------------------------------------------------------------
#-- Path to executables --------------------------------------------------------------
#-------------------------------------------------------------------------------------
exec_distrib_to_surface = "E:/Code/Dissertation/Dissertation_NDF/build/src/Release/distrib_to_surface.exe"
exec_virtual_gonio      = "E:/Code/Dissertation/Dissertation_NDF/build/src/Release/virtual_gonio.exe"
exec_plot_scattering    = "E:/Code/Dissertation/Dissertation_NDF/build/src/Release/plot_scattering.exe"
exec_plot_slope_distrib = "E:/Code/Dissertation/Dissertation_NDF/build/src/Release/plot_slope_distribution.exe"
exec_tekari_converter   = "E:/Code/Dissertation/Dissertation_NDF/build/src/Release/tekari_converter.exe"

#-------------------------------------------------------------------------------------
#-- Path to directories --------------------------------------------------------------
#-------------------------------------------------------------------------------------
folder_constraints  = "E:/Code/Dissertation/Dissertation_NDF/resources/Constraints/"
folder_piecewise_distribs = "E:/Code/Dissertation/Dissertation_NDF/resources/PiecewiseLinearDistributions/"
folder_data         = "E:/Code/Dissertation/Dissertation_NDF/data/"
folder_distrib      = folder_data + "00-distribs/"
folder_material     = folder_data + "00-materials/"
folder_surface      = folder_data + "01-surfaces/"
folder_stats        = folder_data + "01-surfaces-stats/"
folder_bsdf         = folder_data + "02-bsdfs/"
folder_plots        = folder_data + "03-plots/"
folder_figures      = folder_data + "04-figures/"

#-------------------------------------------------------------------------------------
#-- Distribution parameters ----------------------------------------------------------
#-------------------------------------------------------------------------------------
#-- Distribution Name ( beckmann , ggx , std (for student-t))
distribution    = ["beckmann"]
#-- Distribution sigma (alpha) used for beckmann, ggx, student-t
sigma           = [[0.25,0.25]]
#-- Distribution gamma used for student-t ndf
gamma           = []
#-- Piecewise linear ndf using files in ressources/PiecewiseLinearDistributions/
using_piecewise_linear_ndf = False 

#-------------------------------------------------------------------------------------
#-- Material parameters --------------------------------------------------------------
#-------------------------------------------------------------------------------------
#-- Requested facet materials (mirror,conductor,dielectric) as multiple lists of strings
#--     - mirror    :   <mirror> (example: ["mirror"])
#--     - conductor :   <conductor, name_of_the_conductor> (example: ["conductor", "Au"])
#--                 in resources/IOR/
#--     - diffuse   :   <reflectance> (example: ["diffuse", "1.0"])
#--     - dielectric:   <dielectric, interior_medium, exterior_medium> (example: ["dielectric", "water", "air"])
#--                 in [vacuum, helium, hydrogen, air, carbon dioxide, water, acetone, ethanol, carbon tetrachloride,
#--                     glycerol, benzene, silicone oil, bromine, water ice, fused quartz, pyrex, acrylic glass,
#--                     polypropylene, bk7, sodium chloride, amber, pet, diamond]
#-------------------------------------------------------------------------------------
material = [["mirror"]]

#-------------------------------------------------------------------------------------
#-- Surface parameters --------------------------------------------------------------- 
#-- If use_constraints is enabled the patch_size is directly the constraint image size
#-------------------------------------------------------------------------------------
#-- Patch size
patch_size      = [512]
#-- Iterations 
iterations      = 150
#-- Applying surface constraints using heighmaps in ressources/Constraints/
use_constraints = False
#-- Max Height
use_height_limit = False 
height_limit = 100
#-- If enabled, generates heightmaps and slopes of each iterations
enabled_statistics = True

#-------------------------------------------------------------------------------------
#-- Sensor parameters ---------------------------------------------------------------- 
#-------------------------------------------------------------------------------------
#-- Sensor precision : 0 (debug purpose only), 1, 2, 3 or 4 
sensor_size     = 1
#-- Ray Samples per facet
samples         = 32
#-- List : \theta_i considered
list_theta_i    = [0.00,0.50,1.00,1.50]
#-- List : \phi_i considered
list_phi_i      = [0.00]

#-------------------------------------------------------------------------------------
#-- Display parameters --------------------------------------------------------------- 
#-------------------------------------------------------------------------------------
figure_size 	= 1024
#-- Figure file format ( 0:PNG (clamped) , 1:EXR , 2:HDR , 3:PFM )
figure_format   = 1
correlated      = True
compare         = True
