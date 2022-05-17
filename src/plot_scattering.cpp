/*
    MIT License

    Copyright (c) 2020 Arthur Cavalier, Mickaël Ribardière and Benjamin Bringier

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

//: # PLOT_SCATTERING
//: 
//: `plot_scattering` is a command line program which generate plots from measured data.
//: These data must be acquired using the virtual gonioreflectometer (`virtual_gonio`). 
//: 
//: `plot_scattering` usage :
//:~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~bash
//: plot_scattering.exe :
//:     --filename               (required : string)     :      Data file (.dat)
//:     --header                 (required : string)     :      Header file (.txt)
//:     --output                 (required : string)     :      Output file name (no extension required)
//:     --theta-i                (required : float)      :      Studied incidence theta (radians)
//:     --phi-i                  (required : float)      :      Studied incidence phi (radians)
//:     --format                 (optional : integer)    :      Output file format (0:png (clamped), 1:exr, 2:hdr, 3:pfm) (default is exr)
//:     --image-size             (optional : integer)    :      Output Figure size (even number)
//:     --compare                (optional : boolean)    :      Comparison with analytic NDF
//:     --correlated             (optional : boolean)    :      Using the correlated masking term
//:~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//:
//: The main code is organised as follows :
//: 1. parsing the input data file
//: 2. plot the measures of L1 and L2+ and export it to multiple .png image files
//: 3. if the user want, this program can export the analytic ndf plot for comparison purpose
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

/**
 * @brief Keep the part after the input pattern
 */
std::string string_keep_last_of(const std::string& filename, const std::string & pattern)
{
    size_t last = filename.find_last_of(pattern);
    if (last == std::string::npos) return filename;
    return filename.substr(last+1); 
}

/**
 * @brief Plot Measured Data
 * 
 * Create an image showing the measured data.
 * Fetch the sensor data and writes two spectrum arrays (L1 and L2+)
 * 
 * @param sensor_desc       The sensor description struct
 * @param requested_sensor  The requested sensor ID (reflected, refracted)
 * @param array_L1          The outputed l1 scattering plot data
 * @param array_L2          The outputed l2+ scattering plot data
 * @param image_size        The image size
 */
void plot_measured_data(
        const GonioSensor & sensor,
        const SensorID & requested_sensor,
        std::vector<Spectrum> & array_L1, 
        std::vector<Spectrum> & array_L2,
        scalar & energy_L1,
        scalar & energy_L2,
        const int & image_size 
    );

/**
 * @brief Plot Analytic Data
 * 
 * Create an image showing the expected L1 scattering plot for a specific $\omega_i = (\theta_i;\phi_i)$ 
 * 
 * @param distribinfo               The NDF description struct
 * @param bsdfinfo                  The BSDF description struct
 * @param sensor                    The sensor used to measure to compute the total hemispherical energy
 * @param array_ndf                 The outputed l1 analytic plot
 * @param image_size                The image size
 * @param theta_i                   The input \f$ \theta_i \f$
 * @param phi_i                     The input \f$ \phi_i \f$
 * @param use_correlated_gaf        If true, use the height correlated gaf of the distribution masking term
 * @param lobe_below                If dielectric, considering the lobe below the surface
 */
void plot_analytic_model(
        const DistribParameters & distribinfo, 
        const BSDFParameters & bsdfinfo,
        const GonioSensor & sensor,
        std::vector<Spectrum> & array_ndf,
        scalar & energy,
        const int & image_size,
        const float & theta_i,
        const float & phi_i,
        bool use_correlated_gaf,
        bool lobe_below
    );

/**
 * @brief Write an Image file
 * 
 * Write the output image file in the requested format. (Default is .exr)
 * 
 * @param filename  The image output filepath
 * @param data      The image data
 * @param imgwidth  The image size
 * @param format    The image format (0: png , 1:exr (default), 2:hdr , 3:pfm)
 */
void write_figure(
        const std::string & filename,
        const std::vector<Spectrum> & data,
        const int & imgwidth,
        const int & format
    );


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
    std::string arg_filename;       command_parse_string(   &arg_filename       , ""    , "filename"    , "Data file (.dat)"                            , true  );
    std::string arg_header;         command_parse_string(   &arg_header         , ""    , "header"      , "Header file (.txt)"                          , true  );
    std::string arg_output;         command_parse_string(   &arg_output         , ""    , "output"      , "Output file name (no extension required)"    , true  );
    float       arg_theta;          command_parse_float(    &arg_theta          , 0.f   , "theta-i"     , "Studied incidence theta (radians)"           , true );
    float       arg_phi;            command_parse_float(    &arg_phi            , 0.f   , "phi-i"       , "Studied incidence phi (radians)"             , true );
    
    int         arg_format;         command_parse_integer(  &arg_format         , 1     , "format"      , "Export format (0:PNG,1:EXR,2:HDR,3:PFM)"     , false );
    int         arg_image_size;     command_parse_integer(  &arg_image_size     , 256   , "image-size"  , "Output Figure size (even number)"            , false );
    bool        arg_compare;        command_parse_boolean(  &arg_compare        , false , "compare"     , "Comparison with analytic NDF"                , false );    
    bool        arg_correlated_gaf; command_parse_boolean(  &arg_correlated_gaf , false , "correlated"  , "Using the correlated masking term"           , false );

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
    float theta_i   = arg_theta;
    float phi_i     = arg_phi;

    bool status = parse_distribution_file(arg_header, &desc_distrib, &desc_bsdf);
    if(!status)
    {
        std::cout << "Error while parsing header file" << std::endl;
        return(0);
    }
    bool is_dielectric = (desc_bsdf.info == BSDFType::BxDF_DIELECTRIC); 

    
    std::ifstream fs;
    fs.open(arg_filename.c_str() , std::ios_base::binary);
    if(!fs.is_open()) 
    {
        std::cout << "Failed to read the input file" << std::endl;
        return(-1);
    }
    GonioSensor sensor(fs,is_dielectric); 
    



    //=======================================================================================
    //=== Create data arrays
    //=======================================================================================
    std::vector<Spectrum> array_L1, array_L2, array_analytic;

    scalar energy[12] = {
    /* 00:energy_reflect_analytic          , 01:energy_reflect_L1          , 02:energy_reflect_L2           */ 
    /* 03:energy_refract_analytic          , 04:energy_refract_L1          , 05:energy_refract_L2           */ 
    /* 06:energy_reflect_frombelow_analytic, 07:energy_reflect_frombelow_L1, 08:energy_reflect_frombelow_L2 */ 
    /* 09:energy_refract_frombelow_analytic, 10:energy_refract_frombelow_L1, 11:energy_refract_frombelow_L2 */ 
    }; 

    //=======================================================================================
    //=== Get sensor data for a (theta_i;phi_i) and export
    //=======================================================================================
    plot_measured_data(sensor, SensorID::REFLECT, array_L1, array_L2, energy[1], energy[2], arg_image_size);
    write_figure(arg_output+"_L1", array_L1, arg_image_size, arg_format);
    write_figure(arg_output+"_L2", array_L2, arg_image_size, arg_format);

    std::string header_name = string_keep_last_of(arg_header,"/");
    printf("# Plotted incidence (%.2f;%.2f) L1 & L2+ from %s.\n", theta_i, phi_i, header_name.c_str()); 

    if(is_dielectric)
    {
        plot_measured_data(sensor, SensorID::REFRACT, array_L1, array_L2, energy[4], energy[5], arg_image_size);
        write_figure(arg_output+"_L1_refract", array_L1, arg_image_size, arg_format);
        write_figure(arg_output+"_L2_refract", array_L2, arg_image_size, arg_format);

        GonioSensor sensor_lit_from_below(fs,is_dielectric);
        plot_measured_data(sensor_lit_from_below, SensorID::REFLECT, array_L1, array_L2, energy[7], energy[8], arg_image_size);
        write_figure(arg_output+"_L1_from-below", array_L1, arg_image_size, arg_format);
        write_figure(arg_output+"_L2_from-below", array_L2, arg_image_size, arg_format);
        plot_measured_data(sensor_lit_from_below, SensorID::REFRACT, array_L1, array_L2, energy[10], energy[11], arg_image_size);
        write_figure(arg_output+"_L1_from-below_refract", array_L1, arg_image_size, arg_format);
        write_figure(arg_output+"_L2_from-below_refract", array_L2, arg_image_size, arg_format);
    }

    /* close filestream */
    fs.close();
    //=======================================================================================
    //=== Comparison with analytic NDF model for a (theta_i;phi_i)
    //=======================================================================================
    if(arg_compare)
    {
        plot_analytic_model(desc_distrib, desc_bsdf, sensor, array_analytic, energy[0], arg_image_size, theta_i, phi_i, arg_correlated_gaf, false);
        write_figure(arg_output+"_reflect_analytic", array_analytic, arg_image_size, arg_format);
        if(is_dielectric)
        {
            plot_analytic_model(desc_distrib, desc_bsdf, sensor, array_analytic, energy[3], arg_image_size, theta_i, phi_i, arg_correlated_gaf, true);
            write_figure(arg_output+"_refract_analytic", array_analytic, arg_image_size, arg_format);
            plot_analytic_model(desc_distrib, desc_bsdf, sensor, array_analytic, energy[6], arg_image_size, m_pi-theta_i, phi_i, arg_correlated_gaf, true);
            write_figure(arg_output+"_reflect_from-below_analytic", array_analytic, arg_image_size, arg_format);
            plot_analytic_model(desc_distrib, desc_bsdf, sensor, array_analytic, energy[9], arg_image_size, m_pi-theta_i, phi_i, arg_correlated_gaf, false);
            write_figure(arg_output+"_refract_from-below_analytic", array_analytic, arg_image_size, arg_format);
        }

        std::ofstream ofs;
        std::string energy_file_output = arg_output+"_energy.txt";
        ofs.open(energy_file_output.c_str());
        if(ofs.is_open()) 
        {
            for(int i=0; i<12; i++)
            {
                ofs << energy[i] << "\n";
            }
        }
        ofs.close();
    }

    sensor.clearSensors();
    return(0);
}



//=======================================================================================
//=== Function :: Fetch sensor data for a specified (theta_i;phi_i) 
//=======================================================================================
//= To plot the measured data :
//= * We clear and resize the vector data accordingly to wanted image size
//= * ForEach pixel $(i;j)$
//=     - We compute the representative $(\theta_o;\phi_o)$
//=     - We fetch the sensor at $(\theta_o;\phi_o)$
//=======================================================================================
void plot_measured_data(
        const GonioSensor & sensor,
        const SensorID & requested_sensor,
        std::vector<Spectrum> & array_L1, 
        std::vector<Spectrum> & array_L2,
        scalar & energy_L1,
        scalar & energy_L2,
        const int & image_size 
    )
{
    array_L1.clear(); array_L1.resize(image_size*image_size); 
    array_L2.clear(); array_L2.resize(image_size*image_size);
    float center = static_cast<float>(image_size) * 0.5f;

    energy_L1 = 0.f;
    energy_L2 = 0.f;
    float sample_count = 0.f;

    for(int i=0 ; i < image_size ; i++)
    {
        for(int j=0 ; j < image_size ; j++)
        {
            float x = static_cast<float>(j) - center;
            float y = static_cast<float>(i) - center;
            float d = std::sqrt( x*x + y*y );

            int index = (i + image_size*j); 

            array_L1[index] = Spectrum(0.f);
            array_L2[index] = Spectrum(0.f);

            if(d < center)
            {
                sample_count += 1.f;
                scalar theta_o = std::asin( d/center );
                scalar phi_o = std::atan2( y , x );
                /* we reverse the sensor by 180 degrees for visualization purpose */
                phi_o += m_pi; 
                /* normally you would prefer do : phi_o = (phi_o<0.f) ; */
                
                sensor.fetch_sensor_data(
                    requested_sensor,
                    theta_o,
                    phi_o,
                    array_L1[index],
                    array_L2[index]
                );
            }
        }
    }

    energy_L1 = sensor.computeReflectedEnergyL1(requested_sensor);
    energy_L2 = sensor.computeReflectedEnergyL2(requested_sensor);
}




//=======================================================================================
//=== Functions :: Evaluate the analytical model (microfacet bsdf) 
//=======================================================================================
//= To plot the analytic model :
//= * We clear and resize the vector data accordingly to wanted image size
//= * We retrieve the requested analytic microfacet distribution (GGX, Beckmann, Student-t, UserDistribution)
//= * We retrieve the requested material data (Mirror, Conductor, Diffuse, etc.)
//= * ForEach pixel $(i;j)$
//=     - We compute the representative $(\theta_o;\phi_o)$
//=     - We calculate the analytic model for $(\theta_i;\phi_i)$
//=======================================================================================
MicrofacetDistribution* retrieve_normal_distribution_function(const DistribParameters & distribdesc)
{
    MicrofacetDistribution* ndfptr;
    switch(distribdesc.info)
    {
        case DISTRIBType::D_BECKMANN:
        {
            ndfptr = new Beckmann(distribdesc.alpha_x,distribdesc.alpha_y);
        }break;

        case DISTRIBType::D_GGX:
        {
            ndfptr = new GGX(distribdesc.alpha_x,distribdesc.alpha_y);
        }break;

        case DISTRIBType::D_STD:
        {
            ndfptr = new StudentT(distribdesc.alpha_x,distribdesc.alpha_y, distribdesc.gamma);
        }break;

        case DISTRIBType::D_USER:
        {
            ndfptr = new PiecewiseLinearNDF(distribdesc.dx, distribdesc.dy);
        }break;

        case DISTRIBType::D_NONE:
        default:
        {
            ndfptr = nullptr;
        }break;

    } 
    return(ndfptr);
}

RoughBSDF* retrieve_rough_bsdf(const BSDFParameters & bsdfdesc, MicrofacetDistribution* ndf, bool gaf)
{
    RoughBSDF* bsdfptr;
    switch(bsdfdesc.info)
    {
        case BSDFType::BxDF_MIRROR:
        {
            bsdfptr = new RoughMirror(ndf,gaf);
        } break;

        case BSDFType::BxDF_LAMBERT:
        {
            Spectrum refl(bsdfdesc.reflectance);
            bsdfptr = new RoughDiffuse(ndf,gaf,refl,128);
        } break;

        case BSDFType::BxDF_CONDUCTOR: 
        {
            Spectrum etaI = Spectrum( IOR::lookup_dielectric_ior(bsdfdesc.ior_exterior) );
            Spectrum etaT, K;
            IOR::lookup_conductor_ior(INDEX_OF_REFRACTION_DIRECTORY + bsdfdesc.material + ".eta.spd" , &etaT);
            IOR::lookup_conductor_ior(INDEX_OF_REFRACTION_DIRECTORY + bsdfdesc.material + ".k.spd"   , &K);
            bsdfptr = new RoughConductor(ndf,gaf,etaI,etaT,K);
        } break;

        case BSDFType::BxDF_DIELECTRIC:
        {
            scalar eta_interior = IOR::lookup_dielectric_ior(bsdfdesc.ior_interior);
            scalar eta_exterior = IOR::lookup_dielectric_ior(bsdfdesc.ior_exterior);
            scalar eta = eta_interior / eta_exterior;
            bsdfptr = new RoughDielectric(ndf,gaf,eta);
        } break;

        case BSDFType::BxDF_NONE:
        default:
        {
            bsdfptr = nullptr;
        }break;
    } 
    return(bsdfptr);
}

scalar compute_analytic_energy(RoughBSDF * bsdf, const GonioSensor & sensor, const float & theta_i, const float & phi_i, bool lobe_below)
{
    scalar sensor_area = 0.f; 
    Spectrum energy(0.f);
    scalar N = static_cast<scalar>(sensor.patchesPerSensor());
    for(size_t patchId = 0; patchId < sensor.patchesPerSensor(); patchId++)
    {
        sensor_area += sensor.patchArea();
        double dtheta_o = 0.f;
        double dphi_o   = 0.f;
        sensor.getPatchCoordinates(patchId,dtheta_o,dphi_o);
        scalar theta_o  = static_cast<scalar>(dtheta_o);
        scalar phi_o    = static_cast<scalar>(dphi_o);
        
        // revert lobe in case of refraction
		if(lobe_below)
		{
			theta_o = m_pi-theta_o;
		}

        Vec3f wo = normalize_3f( Conversion::polar_to_cartesian(theta_o,phi_o) );
        Vec3f wi = normalize_3f( Conversion::polar_to_cartesian(theta_i,phi_i) );
        Vec3f wh = ( wo+wi );
        if( std::abs(wh.length()) <= m_eps_4f )
        {
            energy += Spectrum(0.f);
            continue;
        }
        wh.normalize();
        energy += bsdf->evaluate(wi,wo,wh);
    }
    energy *= sensor_area/N;
    Vec3f Ergb = energy.toRGB();
    return( Ergb.average() );
}


void plot_analytic_model(
        const DistribParameters & distribinfo, 
        const BSDFParameters & bsdfinfo,
        const GonioSensor & sensor,
        std::vector<Spectrum> & array_ndf,
        scalar & energy,
        const int & image_size,
        const float & theta_i,
        const float & phi_i,
        bool use_correlated_gaf,
        bool lobe_below
    )
{
    /* Prepare output data */
    array_ndf.clear(); array_ndf.resize(image_size*image_size);
    /* Compute the image center */
    scalar center = static_cast<scalar>(image_size) * 0.5f;
    /* Prepare the Normal Distribution Function */
    MicrofacetDistribution * ndf = retrieve_normal_distribution_function(distribinfo);
    if(!ndf) { std::cout << "Failed to create Analytic NDF" << std::endl; exit(1); }
    /* Prepare the Rough BRDF */ 
    RoughBSDF * bsdf = retrieve_rough_bsdf(bsdfinfo, ndf, use_correlated_gaf);
    if(!bsdf) { std::cout << "Failed to create Analytic NDF" << std::endl; delete ndf; exit(1); }

    Vec3f wo, wi, wh;
    for(int i=0; i< image_size; i++)
    {
        for(int j=0; j< image_size; j++)
        {
            scalar x = static_cast<scalar>(j) - center;
            scalar y = static_cast<scalar>(i) - center;
            scalar d = std::sqrt( x*x + y*y );

            int index = (i + image_size*j);
            array_ndf[index] = Spectrum(0.f);

            if(d < center) // evaluate analytic bsdf
            {
                double phi = std::atan2(y,x);
                phi = (phi<0.f) ? (phi+=m_2_pi) : phi; 
                double theta = std::asin( d/center );

                double dtheta_o = 0.0;
                double dphi_o = 0.0;

                if(!sensor.fetch_sensor_direction(theta,phi,dtheta_o,dphi_o))
                {
                    // std::cout << "Failed : (" << theta << " ; " << phi << ")\n";
                    array_ndf[index] = Spectrum::fromRGB( Vec3f( 0.f, 0.f, 1.f ) );
                    continue;
                }

                float theta_o   = static_cast<float>(dtheta_o);
                float phi_o     = static_cast<float>(dphi_o);
                
                // revert lobe in case of refraction
                if(lobe_below)
                {
                    theta_o = m_pi-theta_o;
                }
        
                Vec3f wo = normalize_3f( Conversion::polar_to_cartesian(theta_o,phi_o-m_pi) ); // we reverse the wo direction by pi for visualisation purpose
                Vec3f wi = normalize_3f( Conversion::polar_to_cartesian(theta_i,phi_i) );
                wh = wo+wi;
                if( std::abs(wh.length()) <= m_eps_4f)
                {
                    array_ndf[index] = Spectrum(0.f);
                    continue;
                }

                wh = normalize_3f(wh);
                Spectrum model = bsdf->evaluate(wi,wo,wh);
                array_ndf[index] = model;
            }
        }
    }

    energy = compute_analytic_energy(bsdf,sensor,theta_i,phi_i,lobe_below);

    delete ndf;
    delete bsdf;
}

//=======================================================================================
//=== Functions :: Export image files (.png, .hdr, .pfm, .exr)
//=======================================================================================
//= Now the writing functions :
//= * Spectrum -> .png
//= * Spectrum -> .hdr
//= * Spectrum -> .pfm
//= * Spectrum -> .exr 
//=======================================================================================

void write_rgb_png_image(const std::string & filename, const std::vector<Spectrum> & data, const int & imgwidth)
{
    unsigned char* img_pixels = new unsigned char[imgwidth*imgwidth*3]();

    for(int i=0 ; i < imgwidth ; i++)
    {
        for(int j=0 ; j < imgwidth ; j++)
        {
            int pixel_index = i + j*imgwidth;
            // float mean_value = average_3f( plot.m_model[pixel_index].RGB() );
            // float clamped_scaled = Real::clamp(clamped_value * 255.f, 0.f, 255.f);
            float clamped_r_value = static_cast<float>( Real::clamp( data[pixel_index].toRGB().r ,0.f,1.f) );
            float clamped_g_value = static_cast<float>( Real::clamp( data[pixel_index].toRGB().g ,0.f,1.f) );
            float clamped_b_value = static_cast<float>( Real::clamp( data[pixel_index].toRGB().b ,0.f,1.f) );
            img_pixels[pixel_index*3 + 0] = static_cast<unsigned char>( Real::clamp(clamped_r_value * 255.f, 0.f, 255.f) );
            img_pixels[pixel_index*3 + 1] = static_cast<unsigned char>( Real::clamp(clamped_g_value * 255.f, 0.f, 255.f) );
            img_pixels[pixel_index*3 + 2] = static_cast<unsigned char>( Real::clamp(clamped_b_value * 255.f, 0.f, 255.f) );
        }
    }

    int write_status = stbi_write_png(filename.c_str(), imgwidth, imgwidth, 3, img_pixels, 0);
    if(!write_status) { std::cout << "Error while writing png file : " << filename << std::endl; }
    delete[] img_pixels;
}

void write_rgb_hdr_image(const std::string & filename, const std::vector<Spectrum> & data, const int & imgwidth)
{
    float* img_pixels = new float[imgwidth*imgwidth*3]();

    for(int i=0 ; i < imgwidth ; i++)
    {
        for(int j=0 ; j < imgwidth ; j++)
        {
            int pixel_index = i + j*imgwidth;
            img_pixels[pixel_index*3 + 0] = static_cast<float>( data[pixel_index].toRGB().r );
            img_pixels[pixel_index*3 + 1] = static_cast<float>( data[pixel_index].toRGB().g );
            img_pixels[pixel_index*3 + 2] = static_cast<float>( data[pixel_index].toRGB().b );
        }
    }

    int write_status = stbi_write_hdr(filename.c_str(), imgwidth, imgwidth, 3, img_pixels);
    if(!write_status) { std::cout << "Error while writing png file : " << filename << std::endl; }
    delete[] img_pixels;
}

void write_rgb_pfm_image(const std::string & filename, const std::vector<Spectrum> & data, const int & imgwidth)
{
    float* img_pixels = new float[imgwidth*imgwidth*3]();

    for(int i=0; i < imgwidth ; i++)
    {
        for(int j=0; j < imgwidth ; j++)
        {
            int pixel_index = i + j*imgwidth;
            img_pixels[pixel_index*3 + 0] = static_cast<float>( data[pixel_index].toRGB().r );
            img_pixels[pixel_index*3 + 1] = static_cast<float>( data[pixel_index].toRGB().g );
            img_pixels[pixel_index*3 + 2] = static_cast<float>( data[pixel_index].toRGB().b );
        }
    }

    pfmparser_write_rgb_file(filename.c_str(),img_pixels,imgwidth,imgwidth);
    delete[] img_pixels;
}

void write_rgb_exr_image(const std::string & filename, const std::vector<Spectrum> & data, const int & imgwidth)
{
    std::vector<float> images[3];
    images[0].resize(imgwidth*imgwidth);
    images[1].resize(imgwidth*imgwidth);
    images[2].resize(imgwidth*imgwidth);

    /* This time, we need to copy in BGR order because most EXR viewers expect this order. */
    for(int i=0 ; i < imgwidth * imgwidth ; i++)
    {
        images[0][i] = static_cast<float>( data[i].toRGB().b );
        images[1][i] = static_cast<float>( data[i].toRGB().g );
        images[2][i] = static_cast<float>( data[i].toRGB().r );
    }

    EXRHeader header;
    InitEXRHeader(&header);
    header.num_channels = 3;
    
    header.pixel_types = (int *) malloc(sizeof(int) * header.num_channels);
    header.requested_pixel_types = (int *) malloc(sizeof(int) * header.num_channels);
    header.channels = (EXRChannelInfo *) malloc(sizeof(EXRChannelInfo) * header.num_channels);
    strncpy(header.channels[0].name, "B", 255); header.channels[0].name[strlen("B")] = '\0';
    strncpy(header.channels[1].name, "G", 255); header.channels[1].name[strlen("G")] = '\0';
    strncpy(header.channels[2].name, "R", 255); header.channels[2].name[strlen("R")] = '\0';
    for (int i = 0; i < header.num_channels; i++) 
    {
        header.pixel_types[i] = TINYEXR_PIXELTYPE_FLOAT;
        header.requested_pixel_types[i] = TINYEXR_PIXELTYPE_HALF;
    }
    
    EXRImage image;
    InitEXRImage(&image);
    image.num_channels = 3;

    float* image_ptr[3];
    image_ptr[0] = &(images[0].at(0));
    image_ptr[1] = &(images[1].at(0));
    image_ptr[2] = &(images[2].at(0));
    image.width = image.height = imgwidth;
    image.images = (unsigned char**) image_ptr;

    const char* err;
    int ret = SaveEXRImageToFile(&image, &header, filename.c_str(), &err);
    if (ret != TINYEXR_SUCCESS) 
    {
        std::cout << "Error while writing exr file : " << filename << std::endl; 
        std::cout << "Error message : " << err << std::endl; 
    }

    free(header.channels);
    free(header.pixel_types);
    free(header.requested_pixel_types);
}

void write_figure(const std::string & filename, const std::vector<Spectrum> & data, const int & imgwidth, const int & format)
{
    switch(format)
    {
        case 1: write_rgb_exr_image(filename+".exr",data,imgwidth); break;
        case 2: write_rgb_hdr_image(filename+".hdr",data,imgwidth); break;
        case 3: write_rgb_pfm_image(filename+".pfm",data,imgwidth); break;
        case 0:
        default: write_rgb_png_image(filename+".png",data,imgwidth); break;
    }
}
