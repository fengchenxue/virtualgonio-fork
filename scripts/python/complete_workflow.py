import os
import fnmatch
import optparse
import shutil
import subprocess
import glob
import workflow_config
import threading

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

##---------------------------------------------------------
##-- Find Min and Max from a list -------------------------
##---------------------------------------------------------
def find_min_max_from_list(somelist):
    min_value = None
    max_value = None
    for value in somelist:
        if not min_value:
            min_value = value
        if not max_value:
            max_value = value
        elif value < min_value:
            min_value = value
        elif value > max_value:
            max_value = value
    return min_value, max_value

##---------------------------------------------------------
##-- Run a command ----------------------------------------
##---------------------------------------------------------
def run_command(formatted_command_name):
	process = subprocess.Popen(formatted_command_name,shell=False,stdout=subprocess.PIPE)
	out, err = process.communicate()
	print(out.decode(),end='')


##---------------------------------------------------------
##-- Write NDF file ---------------------------------------
##---------------------------------------------------------
def write_ndf_file(Filename, DistributionName, Sigma, listDx, listDy):
	#----------------------------------------------------------------------------------
	if DistributionName == "std":
		for g in workflow_config.gamma:
			FilenameSTD = Filename.replace(".txt","") + "-gamma-" + str(g).replace(".","-") + ".txt" 
			currFile = open(FilenameSTD, "w+")
			currFile.write( DistributionName + "\n")
			currFile.write("DX " + str(Sigma[0]) + "\n")
			currFile.write("DY " + str(Sigma[1]) + "\n")
			currFile.write("gamma " + str(g) + "\n")
			currFile.close()
	#----------------------------------------------------------------------------------
	elif DistributionName == "beckmann" or DistributionName == "ggx":
		currFile = open(Filename, "w+")
		currFile.write( DistributionName + "\n")
		currFile.write("DX " + str(Sigma[0]) + "\n")
		currFile.write("DY " + str(Sigma[1]) + "\n")
		currFile.close()
	#----------------------------------------------------------------------------------
	elif "userdistribution" in DistributionName:
		currFile = open(Filename, "w+")
		currFile.write( "userdistribution\n" )
		if (len(listDx)>0) and (len(listDx) == len(listDy)):
			currFile.write("DX ")
			for d in listDx:
				currFile.write( str(d) + " " )
			currFile.write("\n")
			currFile.write("DY ")
			for d in listDy:
				currFile.write( str(d) + " " )
			currFile.write("\n")
		currFile.close()

def read_user_distrib_profile(filename):
	DX = []
	DY = []
	with open(filename) as fs:
		line = fs.readline().rstrip('\n\r').split()
		for i in range(1,len(line)):
			DX.append(line[i])
		line = fs.readline().rstrip('\n\r').split()
		for i in range(1,len(line)):
			DY.append(line[i])
		fs.close()
	return(DX,DY)

##---------------------------------------------------------
##-- Create the distribution file -------------------------
##---------------------------------------------------------
def create_distribution_file():
	FolderDistrib = workflow_config.folder_distrib
	create_directory_if_not_exists(FolderDistrib)
	for d in workflow_config.distribution:
		for s in workflow_config.sigma:
			SigmaXstr = str( '{:2.2f}'.format( s[0] )).replace(".","-") 
			SigmaYstr = str( '{:2.2f}'.format( s[1] )).replace(".","-") 
			FileName = d + "-sigma-" + SigmaXstr + "-" + SigmaYstr + ".txt"
			write_ndf_file(FolderDistrib + FileName, d, s, [], [])
	if workflow_config.using_piecewise_linear_ndf:
		FolderUserDistrib = workflow_config.folder_piecewise_distribs
		for d in os.listdir(FolderUserDistrib):
			DistribName = "userdistribution-" + d.replace(".txt","")
			FileName = DistribName + ".txt"
			listDx,listDy = read_user_distrib_profile(FolderUserDistrib+d)
			write_ndf_file(FolderDistrib + FileName, DistribName, [], listDx, listDy)

def create_material_file():
	FolderMaterial = workflow_config.folder_material
	create_directory_if_not_exists(FolderMaterial)
	for material in workflow_config.material:
		if(material[0] == "mirror"):
			Filename = material[0] + ".txt"
		elif(material[0] == "dielectric"):
			Filename = material[0] + "-" + material[1] + "-" + material[2] + ".txt"
		elif(material[0] == "diffuse"):
			Filename = material[0] + "-" + material[1].replace(".","-") + ".txt"
		else:
			Filename = material[0] + "-" + material[1] + ".txt"

		currFile = open(FolderMaterial+Filename, "w+")
		currFile.write(material[0] + " ")

		if(material != "mirror"):
			for i in range(1,len(material)):
				currFile.write(str(material[i]) + " ")
		
		currFile.write("\n")
		currFile.close()

##---------------------------------------------------------
##-- Surface Generation -----------------------------------
##---------------------------------------------------------
def surface_generation():
	FolderConstraints = workflow_config.folder_constraints
	FolderDistrib = workflow_config.folder_distrib
	FolderSurface = workflow_config.folder_surface
	create_directory_if_not_exists(FolderSurface)

	FolderStats = workflow_config.folder_stats
	create_directory_if_not_exists(FolderStats)

	for f in os.listdir(FolderDistrib):
		if(workflow_config.use_constraints):
			for imgc in os.listdir(FolderConstraints):
				Filename = f.replace(".txt","") + "_" + os.path.splitext(imgc)[0].replace("_","-")				
					
				file_stats_directory = FolderStats + Filename + "/"
				create_directory_if_not_exists(file_stats_directory)
				create_directory_if_not_exists(file_stats_directory+"normals/")
				if(workflow_config.enabled_statistics):
					create_directory_if_not_exists(file_stats_directory+"stereo/")
					create_directory_if_not_exists(file_stats_directory+"process/")

				command = workflow_config.exec_distrib_to_surface
				command += " --filename " 		+ FolderDistrib + f 
				command += " --output " 		+ FolderSurface + Filename + "-it-" + str(workflow_config.iterations) + ".obj"
				command += " --constraint " 	+ FolderConstraints + imgc
				command += " --iterations " 	+ str(workflow_config.iterations)
				command += " --statistics-dir " + file_stats_directory  

				if(workflow_config.enabled_statistics):
					command += " --statistics "
				else: 
					command += " --no-statistics "
					
				if(workflow_config.use_height_limit):
					command += " --height-limit " + str(workflow_config.height_limit)	

				run_command(command.split()) 
		else:
			for p in workflow_config.patch_size:
				FormatPathSize = str( '{:04d}'.format( p ))
				Filename = f.replace(".txt","") + "_" + FormatPathSize

				file_stats_directory = FolderStats + Filename + "/"
				create_directory_if_not_exists(file_stats_directory)
				create_directory_if_not_exists(file_stats_directory+"normals/")
				if(workflow_config.enabled_statistics):
					create_directory_if_not_exists(file_stats_directory+"stereo/")
					create_directory_if_not_exists(file_stats_directory+"process/")

				command = workflow_config.exec_distrib_to_surface
				command += " --filename " 		+ FolderDistrib + f 
				command += " --output " 		+ FolderSurface + Filename + "-it-" + str(workflow_config.iterations) + ".obj"
				command += " --iterations " 	+ str(workflow_config.iterations)
				command += " --patch-size " 	+ str(p)
				command += " --statistics-dir "	+ file_stats_directory  

				if(workflow_config.enabled_statistics):
					command += " --statistics "	
				else:
					command += " --no-statistics "

				if(workflow_config.use_height_limit):
					command += " --height-limit " + str(workflow_config.height_limit)

				run_command(command.split()) 

##---------------------------------------------------------
##-- Capture with the virtual gonio -----------------------
##---------------------------------------------------------
class myGonioThread (threading.Thread):
	def __init__(self, threadID, commands):
		threading.Thread.__init__(self)
		self.threadID = threadID
		self.commands = commands
		
	def run(self):
		exec_gonio(self.commands, self.threadID)

def exec_gonio(commands, threadID):
	print("VirtualGonio Thread: ID " + str(threadID) + " | " + str(len(commands)) + " commands")
	for c in commands:
		run_command(c.split())


def virtual_gonio(nbThreads = 1):
	FolderSurface = workflow_config.folder_surface
	FolderDistrib = workflow_config.folder_distrib
	FolderBSDF 	  = workflow_config.folder_bsdf
	FolderMaterial = workflow_config.folder_material
	create_directory_if_not_exists(FolderBSDF)

	commands = []
	# Filtering only .obj files:
	for s in fnmatch.filter(os.listdir(FolderSurface), '*.obj'): 
		for m in os.listdir(FolderMaterial):
			size_str_idx = rfind_nth_occurence(s,"_",1) 
			DistribFilename = s[0:size_str_idx] + ".txt"
			SurfaceFilename = s 
			MaterialFilename = m
			FolderOutput = FolderBSDF
			FolderOutput += SurfaceFilename.replace(".obj","_")
			FolderOutput += m.replace(".txt","") + "/"
			create_directory_if_not_exists(FolderOutput)

			for th in workflow_config.list_theta_i:
				for ph in workflow_config.list_phi_i:
					theta_i_str = str( '{:3.2f}'.format( th )).replace(".","-") 
					phi_i_str = str( '{:3.2f}'.format( ph )).replace(".","-") 

					OutputFilename = SurfaceFilename.replace(".obj","")
					OutputFilename += "_" + m.replace(".txt","")
					OutputFilename += "_theta-" + theta_i_str
					OutputFilename += "-phi-" + phi_i_str
					OutputFilename += ".dat"

					command = workflow_config.exec_virtual_gonio
					command += " --surface " 	+ FolderSurface + SurfaceFilename
					command += " --filename " 	+ FolderDistrib + DistribFilename
					command += " --material " 	+ FolderMaterial + MaterialFilename
					command += " --output " + FolderOutput + OutputFilename
					command += " --theta-i " + str(th)
					command += " --phi-i " + str(ph)
					command += " --sensor-precis " + str(workflow_config.sensor_size)
					command += " --samples " + str(workflow_config.samples)
					
					commands.append(command)
					#run_command(command.split())
					
	# prepare threads for all the commands
	threads = []
	for t in range(nbThreads):
		cpt = t
		cmdThread = []
		while cpt < len(commands):
			cmdThread.append(commands[cpt])
			cpt += nbThreads
		threads.append(myGonioThread(t, cmdThread))
	# Start new Threads
	for t in threads:
		t.start()
	# Wait for all threads to complete
	for t in threads:
	    t.join()	
	
	for folders in os.listdir(FolderBSDF):
		HeaderFilePath = FolderBSDF + folders + "/" + folders + "_header.txt"
		headerFile = open(HeaderFilePath, 'a')
		for th in workflow_config.list_theta_i:
			for ph in workflow_config.list_phi_i:
				headerFile.write("%5.2f %5.2f\n" % (th, ph))
		headerFile.close()
				


##---------------------------------------------------------
##-- Plot Data --------------------------------------------
##---------------------------------------------------------
def plot_scattering():
	FolderBSDF 	  = workflow_config.folder_bsdf
	FolderPlots  = workflow_config.folder_plots
	create_directory_if_not_exists(FolderPlots)
	for FolderMeasures in os.listdir(FolderBSDF):
		create_directory_if_not_exists(FolderPlots + FolderMeasures)
		InputMeasureHeader = FolderBSDF + FolderMeasures + "/" + FolderMeasures + "_header.txt"

		for f in os.listdir(FolderBSDF + FolderMeasures):
			if(f.endswith(".dat")):
				InputMeasureFilepath = FolderBSDF + FolderMeasures + "/" + f
				OuputImageFilepath = FolderPlots + FolderMeasures + "/" + f.replace(".dat","")
			
				filenamelist = f.replace(".dat","").split("_")
				incidence_info =  filenamelist[3].split("-")
				theta_str = incidence_info[1] + "." + incidence_info[2]
				phi_str = incidence_info[4] + "." + incidence_info[5]

				command = workflow_config.exec_plot_scattering
				command += " --header " + InputMeasureHeader
				command += " --filename " + InputMeasureFilepath
				command += " --theta-i " + theta_str
				command += " --phi-i " + phi_str
				command += " --output " + OuputImageFilepath
				command += " --image-size " + str(workflow_config.figure_size)
				command += " --format " + str(workflow_config.figure_format)
				if workflow_config.compare:
					command += " --compare "
				if workflow_config.correlated:
					command += " --correlated "
				run_command(command.split()) 


##---------------------------------------------------------
##-- Main Entry -------------------------------------------
##---------------------------------------------------------
if __name__=="__main__":
	# #--- Parsing the command line
	parser = optparse.OptionParser()
	parser.add_option('--only'		, help='Execute a specific task [1-4]'		, default=(-1)	)
	parser.add_option('--surface'	, help='Generate Surface 	(steps 1,2)'	, default=False	, action="store_true")
	parser.add_option('--gonio'		, help='Measurements 		(step 3)'		, default=False	, action="store_true")
	parser.add_option('--plot'		, help='Plotting measures 	(step 4)'		, default=False	, action="store_true")
	parser.add_option('--clean'		, help='Cleaning data directory'			, default=False	, action="store_true")
	parser.add_option('--thread'	, help='Number of threads for gonio'		, default=1)
	(opts, args) = parser.parse_args()
	
	min_phi_i, max_phi_i = find_min_max_from_list(workflow_config.list_phi_i)
	if (min_phi_i < 0.00) or (max_phi_i > 6.28):
		print("list_phi_i must contains values between [0;2pi]")
		exit(1)

	status_only = int(opts.only)
	status_only_gonio = opts.gonio
	status_only_gener = opts.surface
	status_only_plot = opts.plot
	status_clean = opts.clean
	status_nbThreads = int(opts.thread)
	if status_nbThreads > 4:
		print("LOT OF THREADS!")
		print("SWAPPING RISKS! (Check if computer have enough memory)")

	if status_only_gener:
		if status_clean:
			reset_directory_if_exists(workflow_config.folder_distrib)
			reset_directory_if_exists(workflow_config.folder_surface)
			reset_directory_if_exists(workflow_config.folder_stats)
		create_distribution_file()
		surface_generation()
		exit(1)

	if status_only_gonio:
		if status_clean:
			reset_directory_if_exists(workflow_config.folder_material)
			reset_directory_if_exists(workflow_config.folder_bsdf)
		create_material_file()
		virtual_gonio(status_nbThreads)
		exit(1)
	
	if status_only_plot:
		if status_clean:
			reset_directory_if_exists(workflow_config.folder_plots)
		plot_scattering()
		exit(1)

	if status_only == -1:
		if status_clean:
			reset_directory_if_exists(workflow_config.folder_distrib)
			reset_directory_if_exists(workflow_config.folder_material)
			reset_directory_if_exists(workflow_config.folder_surface)
			reset_directory_if_exists(workflow_config.folder_stats)
			reset_directory_if_exists(workflow_config.folder_bsdf)
			reset_directory_if_exists(workflow_config.folder_plots)
		create_distribution_file()
		create_material_file()
		surface_generation()
		virtual_gonio(status_nbThreads)
		plot_scattering()
	else:
		if status_only == 1:
			if status_clean:
				reset_directory_if_exists(workflow_config.folder_distrib)
				reset_directory_if_exists(workflow_config.folder_material)
			create_distribution_file()
			create_material_file()
		elif status_only == 2:			
			if status_clean:
				reset_directory_if_exists(workflow_config.folder_surface)
				reset_directory_if_exists(workflow_config.folder_stats)
			surface_generation()
		elif status_only == 3:
			if status_clean:
				reset_directory_if_exists(workflow_config.folder_bsdf)
			virtual_gonio(status_nbThreads)
		elif status_only == 4:
			if status_clean:
				reset_directory_if_exists(workflow_config.folder_plots)
			plot_scattering()
		
