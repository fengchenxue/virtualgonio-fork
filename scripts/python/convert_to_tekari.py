import os
import fnmatch
import optparse
import shutil
import subprocess
import workflow_config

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
##-- Run a command ----------------------------------------
##---------------------------------------------------------
def run_command(formatted_command_name):
	process = subprocess.Popen(formatted_command_name,shell=False,stdout=subprocess.PIPE)
	out, err = process.communicate()

##---------------------------------------------------------
##-- Plot Data --------------------------------------------
##---------------------------------------------------------
def bsdf_dat_to_tekari(cleanDir):
	FolderBSDF = workflow_config.folder_bsdf
	FolderTekari = workflow_config.folder_data + "tekari/"
	create_directory_if_not_exists(FolderTekari)
	if(cleanDir):
		reset_directory_if_exists(FolderTekari)

	for FolderMeasures in os.listdir(FolderBSDF):
		print("Converting : " + FolderMeasures)
		
		MeasureFilePath = FolderBSDF + FolderMeasures + "/"
		OutputDir = FolderTekari + FolderMeasures + "/"
		create_directory_if_not_exists(OutputDir)

		InputMeasureHeader = MeasureFilePath + FolderMeasures + "_header.txt"

		for measure_data_file in fnmatch.filter(os.listdir(MeasureFilePath), '*.dat'):
			command  = workflow_config.exec_tekari_converter
			command += " --header " + InputMeasureHeader
			command += " --name " + FolderMeasures
			command += " --outdir " + OutputDir
			run_command(command.split()) 

##---------------------------------------------------------
##-- Main Entry -------------------------------------------
##---------------------------------------------------------
if __name__=="__main__":
	# #--- Parsing the command line
	parser = optparse.OptionParser()
	parser.add_option('--clean'		, help='Cleaning tekari directory (if exists)'		, default=False	, action="store_true")
	(opts, args) = parser.parse_args()
	status_clean = opts.clean 
	bsdf_dat_to_tekari(status_clean)