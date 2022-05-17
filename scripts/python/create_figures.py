import os
import optparse
import shutil
import workflow_config
import numpy as np
from pytinyexr import PyEXRImage
from matplotlib import pyplot as plt
from mpl_toolkits.axes_grid1 import make_axes_locatable
from mpl_toolkits.axes_grid1 import ImageGrid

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
##-- Read Energy File -------------------------------------
##---------------------------------------------------------
def filter_almost_zero(floatval):
	if(abs(floatval) < 0.0001):
		return 0.0
	return(floatval)

def read_energy_file(filename):
	with open(filename) as fs:

		line = fs.readline().rstrip('\n\r') 
		if(line == "-nan(ind)"):
			EnergyAnalytic = 0.0;
		else:
			EnergyAnalytic = float(line)	
		
		line = fs.readline().rstrip('\n\r') 
		if(line == "-nan(ind)"):
			EnergyL1 = 0.0;
		else:
			EnergyL1 = float(line)	
		
		line = fs.readline().rstrip('\n\r') 
		if(line == "-nan(ind)"):
			EnergyL2 = 0.0
		else:		
			EnergyL2 = float(line)	

		EnergyAnalytic = filter_almost_zero(EnergyAnalytic)
		EnergyL1 = filter_almost_zero(EnergyL1)
		EnergyL2 = filter_almost_zero(EnergyL2)
		fs.close()

	return(EnergyAnalytic,EnergyL1,EnergyL2)

def read_energy_file_dielectric(filename):
	with open(filename) as fs:
		# reflec
		EnergyAnalytic = float(fs.readline().rstrip('\n\r'))	
		EnergyL1 = float(fs.readline().rstrip('\n\r'))	
		EnergyL2 = float(fs.readline().rstrip('\n\r'))	

		EnergyAnalytic = filter_almost_zero(EnergyAnalytic)
		EnergyL1 = filter_almost_zero(EnergyL1)
		EnergyL2 = filter_almost_zero(EnergyL2)
		
		# refract
		EnergyAnalyticT = float(fs.readline().rstrip('\n\r'))	
		EnergyL1T = float(fs.readline().rstrip('\n\r'))	
		EnergyL2T = float(fs.readline().rstrip('\n\r'))	

		EnergyAnalyticT = filter_almost_zero(EnergyAnalyticT)
		EnergyL1T = filter_almost_zero(EnergyL1T)
		EnergyL2T = filter_almost_zero(EnergyL2T)

		# reflec from below
		EnergyAnalyticFB = float(fs.readline().rstrip('\n\r'))	
		EnergyL1FB = float(fs.readline().rstrip('\n\r'))	
		EnergyL2FB = float(fs.readline().rstrip('\n\r'))	

		EnergyAnalyticFB = filter_almost_zero(EnergyAnalyticFB)
		EnergyL1FB = filter_almost_zero(EnergyL1FB)
		EnergyL2FB = filter_almost_zero(EnergyL2FB)

		# refract from below
		EnergyAnalyticTFB = float(fs.readline().rstrip('\n\r'))	
		EnergyL1TFB = float(fs.readline().rstrip('\n\r'))	
		EnergyL2TFB = float(fs.readline().rstrip('\n\r'))	

		EnergyAnalyticTFB = filter_almost_zero(EnergyAnalyticTFB)
		EnergyL1TFB = filter_almost_zero(EnergyL1TFB)
		EnergyL2TFB = filter_almost_zero(EnergyL2TFB)
		
		fs.close()

	return(EnergyAnalytic,EnergyL1,EnergyL2,EnergyAnalyticT,EnergyL1T,EnergyL2T,EnergyAnalyticFB,EnergyL1FB,EnergyL2FB,EnergyAnalyticTFB,EnergyL1TFB,EnergyL2TFB)

##---------------------------------------------------------
##-- Create Figures ---------------------------------------
##---------------------------------------------------------
def create_row_plot_with_error(fig,axes,theta_row,Analytic,L1,L2,captionAnalytic,captionL1,captionL2,theta,colormap,MaxModel,MaxL2):
	axes[0].set_title(r'Analytic $L_1$')
	axes[1].set_title(r'Simulated $L_1$')
	axes[2].set_title(r'$\neq L_1$')
	axes[3].set_title(r'Simulated $L_{2+}$')
	## Plotting Analytic L1 
	axes[0].set_ylabel(r'$\theta_i = ' + str(theta) + '$')
	im0 = axes[0].imshow(Analytic,interpolation='nearest',cmap=colormap,vmin=0,vmax=MaxModel)
	axes[0].set_xticks([])
	axes[0].set_yticks([])
	axes[0].set_xlabel(r'$E_r = '+ captionAnalytic +'$')
	# Adding a colorbar to the image
	divider = make_axes_locatable(axes[0])
	cax = divider.append_axes("right", size="5%", pad=0.05)
	cbar = fig.colorbar(im0, ax=axes[0], cax=cax)
	cbar.ax.tick_params(labelsize=4) 
	## Plotting Simulated L1 using the same scale 
	im1 = axes[1].imshow(L1,interpolation='nearest',cmap=colormap,vmin=0,vmax=MaxModel)
	axes[1].set_xticks([])
	axes[1].set_yticks([])
	axes[1].set_xlabel(r'$E_r = '+ captionL1 +'$')
	# Adding a colorbar to the image
	divider = make_axes_locatable(axes[1])
	cax = divider.append_axes("right", size="5%", pad=0.05)
	cbar = fig.colorbar(im1, ax=axes[1], cax=cax)
	cbar.ax.tick_params(labelsize=4) 
	## Plotting L1 Difference 
	AbsDiff = abs(Analytic - L1)
	im2 = axes[2].imshow(AbsDiff,interpolation='nearest',cmap='bwr',vmin=0,vmax=MaxModel)
	axes[2].set_xticks([])
	axes[2].set_yticks([])
	# Adding a colorbar to the image
	divider = make_axes_locatable(axes[2])
	cax = divider.append_axes("right", size="5%", pad=0.05)
	cbar = fig.colorbar(im2, ax=axes[2], cax=cax)
	cbar.ax.tick_params(labelsize=4) 
	## Plotting Simulated L2+ using its own scale
	im3 = axes[3].imshow(L2,interpolation='nearest',cmap=colormap,vmin=0,vmax=MaxL2)
	axes[3].set_xticks([])
	axes[3].set_yticks([])
	axes[3].set_xlabel(r'$E_r = '+ captionL2 +'$')
	# Adding a colorbar to the image
	divider = make_axes_locatable(axes[3])
	cax = divider.append_axes("right", size="5%", pad=0.05)
	cbar = fig.colorbar(im3, ax=axes[3], cax=cax)
	cbar.ax.tick_params(labelsize=4) 

def create_multiple_row_plot_with_error(fig,axes,theta_row,Analytic,L1,L2,captionAnalytic,captionL1,captionL2,theta,colormap,MaxModel,MaxL2):
	if(theta_row==0):
		axes[theta_row,0].set_title(r'Analytic $L_1$')
		axes[theta_row,1].set_title(r'Simulated $L_1$')
		axes[theta_row,2].set_title(r'$\neq L_1$')
		axes[theta_row,3].set_title(r'Simulated $L_{2+}$')
	## Plotting Analytic L1 
	axes[theta_row,0].set_ylabel(r'$\theta_i = ' + str(theta) + '$')
	im0 = axes[theta_row,0].imshow(Analytic,interpolation='nearest',cmap=colormap,vmin=0,vmax=MaxModel)
	axes[theta_row,0].set_xticks([])
	axes[theta_row,0].set_yticks([])
	axes[theta_row,0].set_xlabel(r'$E_r = '+ captionAnalytic +'$')
	# Adding a colorbar to the image
	divider = make_axes_locatable(axes[theta_row,0])
	cax = divider.append_axes("right", size="5%", pad=0.05)
	cbar = fig.colorbar(im0, ax=axes[theta_row,0], cax=cax)
	cbar.ax.tick_params(labelsize=4) 
	## Plotting Simulated L1 using the same scale 
	im1 = axes[theta_row,1].imshow(L1,interpolation='nearest',cmap=colormap,vmin=0,vmax=MaxModel)
	axes[theta_row,1].set_xticks([])
	axes[theta_row,1].set_yticks([])
	axes[theta_row,1].set_xlabel(r'$E_r = '+ captionL1 +'$')
	# Adding a colorbar to the image
	divider = make_axes_locatable(axes[theta_row,1])
	cax = divider.append_axes("right", size="5%", pad=0.05)
	cbar = fig.colorbar(im1, ax=axes[theta_row,1], cax=cax)
	cbar.ax.tick_params(labelsize=4) 
	## Plotting L1 Difference 
	AbsDiff = abs(Analytic - L1)
	im2 = axes[theta_row,2].imshow(AbsDiff,interpolation='nearest',cmap='bwr',vmin=0,vmax=MaxModel)
	axes[theta_row,2].set_xticks([])
	axes[theta_row,2].set_yticks([])
	# Adding a colorbar to the image
	divider = make_axes_locatable(axes[theta_row,2])
	cax = divider.append_axes("right", size="5%", pad=0.05)
	cbar = fig.colorbar(im2, ax=axes[theta_row,2], cax=cax)
	cbar.ax.tick_params(labelsize=4) 
	## Plotting Simulated L2+ using its own scale
	im3 = axes[theta_row,3].imshow(L2,interpolation='nearest',cmap=colormap,vmin=0,vmax=MaxL2)
	axes[theta_row,3].set_xticks([])
	axes[theta_row,3].set_yticks([])
	axes[theta_row,3].set_xlabel(r'$E_r = '+ captionL2 +'$')
	# Adding a colorbar to the image
	divider = make_axes_locatable(axes[theta_row,3])
	cax = divider.append_axes("right", size="5%", pad=0.05)
	cbar = fig.colorbar(im3, ax=axes[theta_row,3], cax=cax)
	cbar.ax.tick_params(labelsize=4) 


def load_mean_exr_image(filepath,plotsize):
	ImageEXR = PyEXRImage(filepath)
	ImageMat = np.reshape( np.array(ImageEXR, copy = False) , (plotsize,plotsize,4))[:,:,:3]
	ImageMean = np.dot(ImageMat[...,:3], [0.333, 0.333, 0.333])
	ImageMax = ImageMean.max()
	return ImageMean, ImageMax

def plot_cell(fig,axes,theta_row,theta,cellID,colormap,maxvalue,data,captionEner):	
	im = axes[theta_row,cellID].imshow(data,interpolation='nearest',cmap=colormap,vmin=0,vmax=maxvalue)
	axes[theta_row,cellID].set_xticks([])
	axes[theta_row,cellID].set_yticks([])
	# axes[theta_row,cellID].autoscale(enable=True)
	if captionEner != "#":
		axes[theta_row,cellID].set_xlabel(r'$E_r = '+ captionEner +'$')
	divider = make_axes_locatable(axes[theta_row,cellID])
	cax = divider.append_axes("right", size="5%", pad=0.05)
	cbar = fig.colorbar(im, ax=axes[theta_row,cellID], cax=cax)
	cbar.ax.tick_params(labelsize=4) 

def draw_dielectric_plot(fig,axes,plotpath,plotsize,theta_row,theta,colormap,energy_file_path):
	
	EnergyAnalytic,EnergyL1,EnergyL2,EnergyAnalyticT,EnergyL1T,EnergyL2T,EnergyAnalyticFB,EnergyL1FB,EnergyL2FB,EnergyAnalyticTFB,EnergyL1TFB,EnergyL2TFB = read_energy_file_dielectric(energy_file_path)
	caption_E_Analytic = str( '{:1.3f}'.format( EnergyAnalytic ))
	caption_E_Sim_L1 = str( '{:1.3f}'.format( EnergyL1 ))
	caption_E_Sim_L2 = str( '{:1.3f}'.format( EnergyL2 ))
	caption_E_AnalyticT = str( '{:1.3f}'.format( EnergyAnalyticT ))
	caption_E_Sim_L1T = str( '{:1.3f}'.format( EnergyL1T ))
	caption_E_Sim_L2T = str( '{:1.3f}'.format( EnergyL2T ))
	caption_E_AnalyticFB = str( '{:1.3f}'.format( EnergyAnalyticFB ))
	caption_E_Sim_L1FB = str( '{:1.3f}'.format( EnergyL1FB ))
	caption_E_Sim_L2FB = str( '{:1.3f}'.format( EnergyL2FB ))
	caption_E_AnalyticTFB = str( '{:1.3f}'.format( EnergyAnalyticTFB ))
	caption_E_Sim_L1TFB = str( '{:1.3f}'.format( EnergyL1TFB ))
	caption_E_Sim_L2TFB = str( '{:1.3f}'.format( EnergyL2TFB ))

	## title of each column
	if(theta_row==0):
		axes[theta_row,0].set_title(r'$\mathcal{H}^{+}\ L_1$ analytic')
		axes[theta_row,1].set_title(r'$\mathcal{H}^{+}\ L_1$ simulated')
		axes[theta_row,2].set_title(r'$\neq L_1$')
		axes[theta_row,3].set_title(r'$\mathcal{H}^{+}\ L_{2+} simulated$')
		axes[theta_row,4].set_title(r'$\mathcal{H}^{-}\ L_1$ analytic')
		axes[theta_row,5].set_title(r'$\mathcal{H}^{-}\ L_1$ simulated')
		axes[theta_row,6].set_title(r'$\neq L_1$')
		axes[theta_row,7].set_title(r'$\mathcal{H}^{-}\ L_{2+}$ simulated')
	## Plotting Analytic L1 
	MeanAnalytic, MaxModel = load_mean_exr_image(plotpath + "_reflect_analytic.exr", plotsize)
	axes[theta_row,0].set_ylabel(r'$\theta_i = ' + str(theta) + '$')
	plot_cell(fig,axes,theta_row,theta,0,colormap,MaxModel,MeanAnalytic,caption_E_Analytic)
	## Plotting Simulated L1 
	MeanL1, MaxL1 = load_mean_exr_image(plotpath + "_L1.exr", plotsize)
	plot_cell(fig,axes,theta_row,theta,1,colormap,MaxL1,MeanL1,caption_E_Sim_L1)
	## Plotting Error L1 
	plot_cell(fig,axes,theta_row,theta,2,"bwr",MaxModel,abs(MeanAnalytic - MeanL1),"#")
	## Plotting Simulated L2 
	MeanL2, MaxL2 = load_mean_exr_image(plotpath + "_L2.exr", plotsize)
	plot_cell(fig,axes,theta_row,theta,3,colormap,MaxL2,MeanL2,caption_E_Sim_L2)

	## Plotting Analytic refracted L1 
	MeanAnalytic, MaxModel = load_mean_exr_image(plotpath + "_refract_analytic.exr", plotsize)
	plot_cell(fig,axes,theta_row,theta,4,colormap,MaxModel,MeanAnalytic,caption_E_AnalyticT)
	## Plotting Simulated refracted L1 
	MeanL1, MaxL1 = load_mean_exr_image(plotpath + "_L1_refract.exr", plotsize)
	plot_cell(fig,axes,theta_row,theta,5,colormap,MaxL1,MeanL1,caption_E_Sim_L1T)
	## Plotting Error refracted L1 
	plot_cell(fig,axes,theta_row,theta,6,"bwr",MaxModel,abs(MeanAnalytic - MeanL1),"#")
	## Plotting Simulated refracted L2 
	MeanL2, MaxL2 = load_mean_exr_image(plotpath + "_L2_refract.exr", plotsize)
	plot_cell(fig,axes,theta_row,theta,7,colormap,MaxL2,MeanL2,caption_E_Sim_L2T)

	## Lit from below
	## Plotting Analytic refracted L1 
	MeanAnalytic, MaxModel = load_mean_exr_image(plotpath + "_refract_from-below_analytic.exr", plotsize)
	plot_cell(fig,axes,theta_row+1,theta,0,colormap,MaxModel,MeanAnalytic,caption_E_AnalyticTFB)
	## Plotting Simulated refracted L1 
	MeanL1, MaxL1 = load_mean_exr_image(plotpath + "_L1_from-below_refract.exr", plotsize)
	plot_cell(fig,axes,theta_row+1,theta,1,colormap,MaxL1,MeanL1,caption_E_Sim_L1TFB)
	## Plotting Error refracted L1 
	plot_cell(fig,axes,theta_row+1,theta,2,"bwr",MaxModel,abs(MeanAnalytic - MeanL1),"#")
	## Plotting Simulated refracted L2 
	MeanL2, MaxL2 = load_mean_exr_image(plotpath + "_L2_from-below_refract.exr", plotsize)
	plot_cell(fig,axes,theta_row+1,theta,3,colormap,MaxL2,MeanL2,caption_E_Sim_L2TFB)

	## Plotting Analytic L1 
	MeanAnalytic, MaxModel = load_mean_exr_image(plotpath + "_reflect_from-below_analytic.exr", plotsize)
	axes[theta_row+1,0].set_ylabel(r'$\theta_i = ' + str(3.14-theta) + '$')
	plot_cell(fig,axes,theta_row+1,theta,4,colormap,MaxModel,MeanAnalytic,caption_E_AnalyticFB)
	## Plotting Simulated L1 
	MeanL1, MaxL1 = load_mean_exr_image(plotpath + "_L1_from-below.exr", plotsize)
	plot_cell(fig,axes,theta_row+1,theta,5,colormap,MaxL1,MeanL1,caption_E_Sim_L1FB)
	## Plotting Error L1 
	plot_cell(fig,axes,theta_row+1,theta,6,"bwr",MaxModel,abs(MeanAnalytic - MeanL1),"#")
	## Plotting Simulated L2 
	MeanL2, MaxL2 = load_mean_exr_image(plotpath + "_L2_from-below.exr", plotsize)
	plot_cell(fig,axes,theta_row+1,theta,7,colormap,MaxL2,MeanL2,caption_E_Sim_L2FB)


def create_figures(colormap):
	PlotSize = workflow_config.figure_size
	FolderPlots  = workflow_config.folder_plots
	FolderFigures  = workflow_config.folder_figures
	create_directory_if_not_exists(FolderFigures)

	for FolderDistribPlots in os.listdir(FolderPlots):
		print(FolderDistribPlots)
		PlotInfo = FolderDistribPlots.split("_")	# [ beckmann-sigma-0-25-0-25 , 1024-it-500 , dielectric-amber-air ]
		DistributionInfo = PlotInfo[0].split("-")	# [ beckmann , sigma , 0 , 25 , 0 , 25 ]
		SurfaceInfo = PlotInfo[1].split("-")		# [ 1024 , it , 500 ]
		MaterialInfo = PlotInfo[2].split("-")		# [ dielectric , amber , air ]

		Distribution = DistributionInfo[0]
		DistribDesc = ""

		if(Distribution=="userdistribution"):
			DistribDesc = "(profile : " + DistributionInfo[1] + ")"
		else:
			SigmaX = r'$\sigma_x = ' + DistributionInfo[2] + "." + DistributionInfo[3] + '$'
			SigmaY = r'$\sigma_y = ' + DistributionInfo[4] + "." + DistributionInfo[5] + '$'
			if(Distribution=="std"):
				Gamma = r'$\gamma = ' + DistributionInfo[7] + "." + DistributionInfo[8] + '$'
				DistribDesc = "(" +SigmaX+";"+SigmaY+";"+Gamma+")"
			else:
				DistribDesc = "(" +SigmaX+";"+SigmaY +")"

		SurfaceSize = SurfaceInfo[0]
		SurfaceIter = SurfaceInfo[2]
		SurfaceDesc = r"($" + SurfaceSize + "^2$;" + SurfaceIter + "it)"

		for ph in workflow_config.list_phi_i:
			phi_i_str = str( '{:3.2f}'.format( ph )).replace(".","-") 
			FigureFolder = FolderFigures+FolderDistribPlots+"_phi_" + phi_i_str + "/"
			create_directory_if_not_exists(FigureFolder)

			theta_row = 0
			theta_used = len(workflow_config.list_theta_i)


			w = 8.27 # A4 width
			h = 1.97 * theta_used + 0.59
			fig, axes = plt.subplots(nrows=theta_used, ncols=4, figsize=(w,h))			
			if MaterialInfo[0] == "dielectric" :
				w = 1.5 * 11.68 # 1.5 * A4 height
				h = 1.97 * theta_used * 2 + 0.59
				fig, axes = plt.subplots(nrows=theta_used*2, ncols=8, figsize=(w,h))			

			fig.suptitle(Distribution + " - " + DistribDesc + " - " + SurfaceDesc + " - $\phi_i = " + str(ph) + "$")
			plt.subplots_adjust(left=None, bottom=None, right=None, top=None, wspace=None, hspace=None)

			# fig, axes = plt.subplots(nrows=theta_used, ncols=4, figsize=(8.27,11.69))			
			# if MaterialInfo[0] == "dielectric" :
			# 	fig, axes = plt.subplots(nrows=theta_used*2, ncols=8,  figsize=(23.38,11.27))			

			# # fig, axes = plt.subplots(nrows=theta_used, ncols=4, figsize=(8.27,11.69))			
			# fig.suptitle(Distribution + " - " + DistribDesc + " - " + SurfaceDesc + " - $\phi_i = " + str(ph) + "$")
			# # plt.subplots_adjust(left=None, bottom=None, right=None, top=None, wspace=None, hspace=None)
			
			for th in workflow_config.list_theta_i:
				theta_i_str = str( '{:3.2f}'.format( th )).replace(".","-") 

				FigureName = FolderDistribPlots
				FigureName += "_theta-" + theta_i_str
				FigureName += "-phi-" + phi_i_str
				FigurePath = FigureFolder+FigureName+".pdf"

				PlotPath = FolderPlots+FolderDistribPlots+"/"
				energy_file_path = PlotPath + FigureName + "_energy.txt"
				if MaterialInfo[0] != "dielectric" :
					analytic_plot_path = PlotPath + FigureName + "_reflect_analytic.exr"
					measured_L1_plot_path = PlotPath + FigureName + "_L1.exr"
					measured_L2_plot_path = PlotPath + FigureName + "_L2.exr"

					EnergyAnalyticL1,EnergyL1,EnergyL2 = read_energy_file(energy_file_path)
					caption_E_Analytic = str( '{:1.3f}'.format( EnergyAnalyticL1 ))
					caption_E_Sim_L1 = str( '{:1.3f}'.format( EnergyL1 ))
					caption_E_Sim_L2 = str( '{:1.3f}'.format( EnergyL2 ))

					# Loading EXR for Analytic
					AnalyticEXR = PyEXRImage(analytic_plot_path)
					AnalyticMat = np.reshape( np.array(AnalyticEXR, copy = False) , (PlotSize,PlotSize,4))[:,:,:3]
					AnalyticMean = np.dot(AnalyticMat[...,:3], [0.333, 0.333, 0.333])
					MaxModel = AnalyticMean.max()

					# Loading EXR for Measured L1
					L1EXR = PyEXRImage(measured_L1_plot_path)
					L1Mat = np.reshape( np.array(L1EXR, copy = False) , (PlotSize,PlotSize,4))[:,:,:3]
					L1Mean = np.dot(L1Mat[...,:3], [0.333, 0.333, 0.333])
					
					# Loading EXR for Measured L2
					L2EXR = PyEXRImage(measured_L2_plot_path)
					L2Mat = np.reshape( np.array(L2EXR, copy = False) , (PlotSize,PlotSize,4))[:,:,:3]
					L2Mean = np.dot(L2Mat[...,:3], [0.333, 0.333, 0.333])
					MaxL2 = L2Mean.max()
						
					if(theta_used == 1):
						create_row_plot_with_error(fig,axes,theta_row,AnalyticMean,L1Mean,L2Mean,caption_E_Analytic,caption_E_Sim_L1,caption_E_Sim_L2,th,colormap,MaxModel,MaxL2)
					else:
						create_multiple_row_plot_with_error(fig,axes,theta_row,AnalyticMean,L1Mean,L2Mean,caption_E_Analytic,caption_E_Sim_L1,caption_E_Sim_L2,th,colormap,MaxModel,MaxL2)

					theta_row += 1
				else:
					PlotPath = FolderPlots+FolderDistribPlots+"/"+FigureName
					draw_dielectric_plot(fig,axes,PlotPath,PlotSize,theta_row,th,colormap,energy_file_path)
					theta_row += 2

			if MaterialInfo[0] != "dielectric" :
				fig.tight_layout()
			plt.savefig(FigurePath,dpi=200)
			plt.close(fig)

##---------------------------------------------------------
##-- Main Entry -------------------------------------------
##---------------------------------------------------------
if __name__=="__main__":
	# #--- Parsing the command line
	parser = optparse.OptionParser()
	parser.add_option('--clean'	, help='Cleaning data directory', default=False, action="store_true")
	parser.add_option('--colormap', help='Chose the colormap', default="plasma")

	# colormap = 'magma'
	# colormap = 'viridis'
	# colormap = 'plasma'
	# colormap = 'inferno'

	(opts, args) = parser.parse_args()
	status_clean = opts.clean
	status_colormap = opts.colormap

	#Checking if generated images are EXRs
	if(workflow_config.figure_format != 1):
		print("This script only operates on Exr images.")
		print("Please set workflow_config.figure_format to 1 and generate plots using python complete_workflow.py --only=4.")
		exit(1)
		
	if status_clean:
		reset_directory_if_exists(workflow_config.folder_figures)
	create_figures(status_colormap)

