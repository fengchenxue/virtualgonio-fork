import os
import fnmatch
import optparse
import shutil
import subprocess
import glob
import workflow_config
import math
import numpy as np
from matplotlib import pyplot as plt
from mpl_toolkits.axes_grid1 import make_axes_locatable

##---------------------------------------------------------
##-- Read a pfm file --------------------------------------
##---------------------------------------------------------
def read_pfm(file):
	file = open(file, 'rb')
	header = file.readline().rstrip()
	pfmheader = header.decode('ascii').split(" ") # PF 1024 1024 -1.0000

	pfmtype = pfmheader[0]
	width = int(pfmheader[1])
	height = int(pfmheader[2])
	scale = float(pfmheader[3])

	if pfmtype == 'PF':
		color = True    
	elif pfmtype == 'Pf':
		color = False
	else:
		raise Exception('Not a PFM file.')

	if scale < 0: # little-endian
		endian = '<'
	else:
		endian = '>' # big-endian

	data = np.fromfile(file, endian + 'f')
	shape = (height, width, 3) if color else (height, width)
	return np.reshape(data, shape)

##---------------------------------------------------------
##-- Reset requested directory ----------------------------
##---------------------------------------------------------
def reset_directory_if_exists(directory_name):
	if os.path.exists(directory_name):
		shutil.rmtree(directory_name)
	os.mkdir(directory_name)

def create_directory_if_not_exists(directory_name):
	if not os.path.exists(directory_name):
		os.mkdir(directory_name)
		
##---------------------------------------------------------
##-- Find nth occurrence of a substring + Reverse ---------
##---------------------------------------------------------
def find_nth_occurence(sourcestring, substring, nth):
	start = sourcestring.find(substring)
	while start >= 0 and nth>1:
		start = sourcestring.find(substring,start+len(substring))
		nth -= 1
	return( start )

def rfind_nth_occurence(sourcestring, substring, nth):
	start = sourcestring.rfind(substring)
	while start >= 0 and nth>1:
		start = sourcestring.rfind(substring,start+len(substring))
		nth -= 1
	return( start )

def remap(value, original_min, original_max, new_min, new_max):
	return new_min + (((value - original_min) / (original_max - original_min)) * (new_max - new_min))

##---------------------------------------------------------
##-- Run a command ----------------------------------------
##---------------------------------------------------------
def run_command(formatted_command_name):
	process = subprocess.Popen(formatted_command_name,shell=False,stdout=subprocess.PIPE)
	out, err = process.communicate()
	# print(out.decode(),end='')

##---------------------------------------------------------
##-- Plot Data --------------------------------------------
##---------------------------------------------------------
def plot_slope_distribution(cleanDir):
	FolderStats = workflow_config.folder_stats
	FolderSurface = workflow_config.folder_surface
	FolderDistrib = workflow_config.folder_distrib

	for surface in fnmatch.filter(os.listdir(FolderSurface), '*.obj'): 
		SlopeInfo = surface.split("_")  # [beckmann-sigma-0-25-0-25,0256-it-250.obj]
		SurfaceName = SlopeInfo[0] + "_" + SlopeInfo[1].split("-")[0] # "beckmann-sigma-0-25-0-25" + [0256,it,250][0]
		FolderInputNormals = FolderStats + SurfaceName + "/normals/" 
		FolderSlopes = FolderStats + SurfaceName + "/slopes/"
		if(cleanDir):
			reset_directory_if_exists(FolderSlopes)
		else:
			create_directory_if_not_exists(FolderSlopes)

		#-- Parse Name of Distribution
		DistribInfo = SlopeInfo[0] # beckmann-sigma-0-25-0-25
		ImageSize = int(SlopeInfo[1].split("-")[0])

		#-- Display sampled slopes + analytic P22
		command = workflow_config.exec_plot_slope_distrib
		command += " --input " 		+ FolderInputNormals + "normalmap.pfm"
		command += " --histogram " 	+ FolderSlopes + "sampled_distribution.pfm"
		command += " --image-size "	+ str(ImageSize)
		command += " --distrib " 	+ FolderDistrib + DistribInfo + ".txt"
		command += " --out-distrib "+ FolderSlopes + "analytic_distribution.pfm"
		run_command(command.split()) 

		#-- Display last iteration slopemap distribution
		command = workflow_config.exec_plot_slope_distrib
		command += " --input " 		+ FolderSurface + surface.replace(".obj","_slopemap.pfm")
		command += " --histogram " 	+ FolderSlopes + "process_output_slopemap.pfm"
		command += " --image-size "	+ str(ImageSize)
		run_command(command.split()) 

		#-- Display the surface mesh distribution
		command = workflow_config.exec_plot_slope_distrib
		command += " --input " 		+ FolderSurface + surface
		command += " --histogram " 	+ FolderSlopes + "process_output_mesh.pfm"
		command += " --image-size "	+ str(ImageSize)
		run_command(command.split()) 

def plot_histograms(colormap):
	FolderStats = workflow_config.folder_stats
	for FolderSurfaces in os.listdir(FolderStats):
		print(FolderSurfaces)

		FolderSlopes = FolderStats + FolderSurfaces + "/slopes/"

		fig, axes = plt.subplots(nrows=1, ncols=4)
		analytic_plot 			= read_pfm(FolderSlopes + "analytic_distribution.pfm")
		slope_histogram_plot 	= read_pfm(FolderSlopes + "sampled_distribution.pfm")
		slope_iteration_plot 	= read_pfm(FolderSlopes + "process_output_slopemap.pfm")
		mesh_iteration_plot 	= read_pfm(FolderSlopes + "process_output_mesh.pfm")
		
		MaxAnalytic = analytic_plot.max()
		analytic_plot /= MaxAnalytic 
		
		MaxSlope = slope_histogram_plot.max()
		slope_histogram_plot /= MaxSlope 
		slope_iteration_plot /= MaxSlope
		mesh_iteration_plot  /= MaxSlope

		axes[0].set_title(r'Analytic')
		axes[0].set_xticks([])
		axes[0].set_yticks([])
		im0 = axes[0].imshow(analytic_plot,interpolation='nearest',cmap=colormap,vmin=0, vmax=1.0)
		divider = make_axes_locatable(axes[0])
		cax = divider.append_axes("right", size="5%", pad=0.05)
		cbar = fig.colorbar(im0, ax=axes[0], cax=cax)
		cbar.ax.tick_params(labelsize=4) 

		axes[1].set_title(r'Sampled')
		axes[1].set_xticks([])
		axes[1].set_yticks([])
		im1 = axes[1].imshow(slope_histogram_plot,interpolation='nearest',cmap=colormap,vmin=0, vmax=1.0)
		divider = make_axes_locatable(axes[1])
		cax = divider.append_axes("right", size="5%", pad=0.05)
		cbar = fig.colorbar(im1, ax=axes[1], cax=cax)
		cbar.ax.tick_params(labelsize=4) 

		axes[2].set_title(r'Slopemap')
		axes[2].set_xticks([])
		axes[2].set_yticks([])
		im2 = axes[2].imshow(slope_iteration_plot,interpolation='nearest',cmap=colormap,vmin=0, vmax=1.0)
		divider = make_axes_locatable(axes[2])
		cax = divider.append_axes("right", size="5%", pad=0.05)
		cbar = fig.colorbar(im2, ax=axes[2], cax=cax)
		cbar.ax.tick_params(labelsize=4) 

		axes[3].set_title(r'Mesh')
		axes[3].set_xticks([])
		axes[3].set_yticks([])
		im2 = axes[3].imshow(mesh_iteration_plot,interpolation='nearest',cmap=colormap,vmin=0, vmax=1.0)
		divider = make_axes_locatable(axes[3])
		cax = divider.append_axes("right", size="5%", pad=0.05)
		cbar = fig.colorbar(im2, ax=axes[3], cax=cax)
		cbar.ax.tick_params(labelsize=4) 

		fig.tight_layout()
		plt.savefig(FolderSlopes+FolderSurfaces+"_slope_distribution.pdf",dpi=400)
		plt.close(fig)

			
##---------------------------------------------------------
##-- Main Entry -------------------------------------------
##---------------------------------------------------------
if __name__=="__main__":
	# #--- Parsing the command line
	parser = optparse.OptionParser()
	parser.add_option('--colormap', help='Chose the colormap', default="plasma")
	parser.add_option('--clean'		, help='Cleaning data directory'		, default=False	, action="store_true")

	# colormap = 'magma'
	# colormap = 'viridis'
	# colormap = 'plasma'
	# colormap = 'inferno'

	(opts, args) = parser.parse_args()
	status_clean = opts.clean
	status_colormap = opts.colormap

	plot_slope_distribution(status_clean)
	plot_histograms(status_colormap)