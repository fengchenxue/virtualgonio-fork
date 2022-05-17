/*
    MIT License

    Copyright (c) 2021 Arthur Cavalier, Mickaël Ribardière and Benjamin Bringier

    Permission is hereby granted, free of charge, to any person obtaining a copy of 
    this software and associated documentation files (the "Software"), to deal in 
    the Software without restriction, including without limitation the rights to 
    use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies 
    of the Software, and to permit persons to whom the Software is furnished to do
    so, subject to the following conditions:

    The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

    THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, 
    INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. 
    IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
    DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, 
    ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.s
*/

//: # Tekari_converter
//: 
//: `tekari_converter` is a command line program which convert measured data to tekari (https://rgl.epfl.ch/software/Tekari) dataset format.
//: These input data must be acquired using the virtual gonioreflectometer (`virtual_gonio`).
//: 
//: `tekari_converter` usage :
//:~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~bash
//: tekari_converter :
//:     --header                 (required : string)     :      Header file (.txt)
//:     --outdir                 (required : string)     :      Output directory 
//:     --name                   (required : string)     :      Output template name (ex: ggx_s025_512 without extension)
//:~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//:
//: The main code is organised as follows :
//: 1. parsing the input data file
//: 2. convert L1, L2+ and L1+L2=ALL in tekari input file format
//:

//-- Cpp Headers -----------------------------
#include <iostream>
#include <random>
//-- Microfacet Distribution -----------------
#include "Microfacet.hpp"
#include "RoughBSDF.hpp"
#include "IOR.hpp"
#include "Fresnel.hpp"
#include "module_internal.hpp"
#include "GonioSensor.hpp"

//-- Utility Parsers -------------------------
#include "parsers/DistribParser.hpp"
#define  ARGV_PARSER_IMPLEMENTATION
#include "parsers/ARGVParser.hpp"
#define PFM_PARSER_IMPLEMENTATION
#include "parsers/pfmparser.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb/stb_image_write.h"

//:!!! WARNING
//:    On Windows platform `tinyexr` uses `windows.h` for utf8 conversion purpose
//:    We **need** to define NOMINMAX because this header rewrite min() and max() functions as macros

//-- TinyEXR lib -----------------------------
#ifdef _WIN32
    #ifndef NOMINMAX
    #define NOMINMAX
    #endif/*NOMINMAX*/
#endif/*_WIN32*/

#define TINYEXR_IMPLEMENTATION
#include "tinyexr/tinyexr.h"
//--------------------------------------------


// === all angles must be converted in degree
void convert_data(	const GonioSensor & sensor,
					const SensorID & requested_sensor,
					const std::string &outputDir,
					const std::string &output,
					bool lobe_below,
					const scalar &intheta,
					const scalar &inphi)
{
	// === prepare output files
	std::ofstream fileL1, fileL2, fileAll;
	fileL1.open(outputDir+output+"_L1.txt");
	fileL2.open(outputDir+output+"_L2.txt");
	fileAll.open(outputDir+output+"_ALL.txt");

	// === write headers
	fileL1 << "#sample_name \"" <<  output << "_L1\"\n";
	fileL2 << "#sample_name \"" <<  output << "_L2\"\n";
	fileAll << "#sample_name \"" <<  output << "_LAll\"\n";
	fileL1 << "#intheta " <<  intheta << "\n";
	fileL1 << "#inphi " <<  inphi << "\n";
	fileL2 << "#intheta " <<  intheta << "\n";
	fileL2 << "#inphi " <<  inphi << "\n";
	fileAll << "#intheta " <<  intheta << "\n";
	fileAll << "#inphi " <<  inphi << "\n";

    scalar N = static_cast<scalar>(sensor.patchesPerSensor());
	fileL1 << "#datapoints_in_file " <<  N << "\n";
	fileL2 << "#datapoints_in_file " <<  N << "\n";
	fileAll << "#datapoints_in_file " <<  N << "\n";

    for(size_t patchId = 0; patchId < sensor.patchesPerSensor(); patchId++)
    {
        double dtheta_o = 0.f;
        double dphi_o   = 0.f;
        sensor.getPatchCoordinates(patchId,dtheta_o,dphi_o);
        scalar theta_o  = static_cast<scalar>(dtheta_o);
        scalar phi_o    = static_cast<scalar>(dphi_o);


		Spectrum L1, L2, LAll;
        sensor.fetch_sensor_data(
            requested_sensor,
            theta_o,
            phi_o,
			L1,
			L2
        );
        LAll = L1 + L2;

        scalar theta_oDeg = theta_o * 180.0 / m_pi;
        scalar phi_oDeg = phi_o * 180.0 / m_pi;
        // revert lobe in case of refraction
		if(lobe_below)
		{
			theta_oDeg = 180.0-theta_oDeg;
		}

        fileL1 << theta_oDeg << " " << phi_oDeg << " " << L1.toRGB().average() << std::endl;
        fileL2 << theta_oDeg << " " << phi_oDeg << " " << L2.toRGB().average() << std::endl;
        fileAll << theta_oDeg << " " << phi_oDeg << " " << LAll.toRGB().average() << std::endl;


    }
	fileL1.close();
	fileL2.close();
	fileAll.close();
}



//=======================================================================================
//=== Main Entry 
//=======================================================================================
//= The main entry function is organized as follows :
//= * Parsing the command line argument
//= * Parsing the measured data file
//= * Fetching the measured data
//= * Writing figures
//= * Finally if comparison is requested, we evaluate and write analytic model
//=======================================================================================
int main(int argc, char* argv[])
{
    //=======================================================================================
    //=== Parsing Arguments (--<command-name-20chars>)
    //======================================================================================= 
    std::string arg_header;     command_parse_string(&arg_header    , ""    , "header"  , "Header file (.txt)"                      , true);
    std::string arg_outputDir;  command_parse_string(&arg_outputDir , "./"  , "outdir"  , "output directory"                        , true);
    std::string arg_filename;   command_parse_string(&arg_filename  , ""    , "name"    , "output template name (ex: ggx_s025_512)" , true);
    if(!command_parse(argc,argv))
    {
        command_print_usage();
        command_print_errors();
        return(1);
    }
    
    //=======================================================================================
    //=== Parsing the measured bsdf file 
    //======================================================================================= 
    DistribParameters   desc_distrib;
    BSDFParameters      desc_bsdf;

    std::vector<std::pair<std::string, std::string> > directions;
    bool status = parse_distribution_file(arg_header, &desc_distrib, &desc_bsdf, directions);
    if(!status)
    {
        std::cout << "Error while parsing header file" << std::endl;
        return(0);
    }
    bool is_dielectric = (desc_bsdf.info == BSDFType::BxDF_DIELECTRIC); 

    // === create dat file name and convert it
    size_t pos = arg_header.find_last_of("_");
    std::string filenameHead = arg_header.substr(0, pos);
    std::string filenameOnly = arg_filename;

    std::vector<Spectrum> array_L1, array_L2;
    for (size_t i = 0; i < directions.size(); ++i)
    {
    	std::string strT = directions[i].first;
    	std::replace(strT.begin(), strT.end(), '.', '-');
    	std::string strP = directions[i].second;
    	std::replace(strP.begin(), strP.end(), '.', '-');

    	std::string filename = filenameHead + "_theta-" + strT + "-phi-" + strP;
    	std::ifstream fs;
		fs.open((filename+".dat").c_str() , std::ios_base::binary);
		if(!fs.is_open())
		{
			std::cout << "Failed to read the input file" << std::endl;
			return(-1);
		}
		GonioSensor sensor(fs,is_dielectric);

		// === lit from above && reflection lobe on H+
		convert_data(sensor, SensorID::REFLECT, arg_outputDir+"/", filenameOnly + "_theta-" + strT + "-phi-" + strP + "_H+", false, std::stof(directions[i].first)*180.0/m_pi, std::stof(directions[i].second)*180.0/m_pi);

	    if(is_dielectric)
	    {
	    	// === lit from above && reflection lobe on H-
			convert_data(sensor, SensorID::REFRACT, arg_outputDir+"/", filenameOnly + "_theta-" + strT + "-phi-" + strP + "_H-", true, std::stof(directions[i].first)*180.0/m_pi, std::stof(directions[i].second)*180.0/m_pi);

			scalar t = m_pi - std::stof(directions[i].first);
			t = roundf(t*100)/100;
			scalar p = std::stof(directions[i].second);
			p = roundf(p*100)/100;

			std::ostringstream st, sp;
			st << t; sp << p;
			strT = st.str(); strP = sp.str();
	    	std::replace(strT.begin(), strT.end(), '.', '-');
	    	std::replace(strP.begin(), strP.end(), '.', '-');

	        GonioSensor sensor_lit_from_below(fs,is_dielectric);
	        // === lit from below && reflection lobe on H-
			convert_data(sensor_lit_from_below, SensorID::REFLECT, arg_outputDir+"/", filenameOnly + "_theta-" + strT + "-phi-" + strP + "_H-", true, std::stof(directions[i].first)*180.0/m_pi, std::stof(directions[i].second)*180.0/m_pi);
	        // === lit from below && reflection lobe on H+
			convert_data(sensor_lit_from_below, SensorID::REFRACT, arg_outputDir+"/", filenameOnly + "_theta-" + strT + "-phi-" + strP + "_H+", false, std::stof(directions[i].first)*180.0/m_pi, std::stof(directions[i].second)*180.0/m_pi);
	    }

		fs.close();
    }

    return(0);
}


