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

//: # PLOT_SLOPE_DISTRIBUTION
//: 
//: `plot_slope_distribution` is a command line program which generate plots of the generated slope distributions.
//: These data must be generated using the surface generation process (`distribution_to_surface.cpp`). 
//: 
//: `plot_slope_distribution` usage :
//:~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~bash
//: plot_scattering.exe :
//:     --input                 (required : string)     :      Wavefront mesh (.obj) or Image slope map (.pfm)
//:     --image-size            (required : integer)    :      Width of the slope map
//:     --histogram             (required : string)     :      Output 2D slope histogram (in .pfm format)
//:     --distrib               (optional : string)     :      Distribution header file (used for analytic comparison)
//:     --out-distrib           (optional : string)     :      Output filename of the analytic distribution plot (in .pfm format)
//:~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//:
//: The main code is organised as follows :
//: 1. parsing the input data file
//: 2. plot the measures of L1 and L2+ and export it to multiple .png image files
//: 3. if the user want, this program can export the analytic ndf plot for comparison purpose
//:

#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>    //- std:: unordered_map

#include "Math.hpp"
#include "Microfacet.hpp"
#include "EmbreeHelpers.hpp"
#include "parsers/DistribParser.hpp"

#define ARGV_PARSER_IMPLEMENTATION
#include "parsers/ARGVParser.hpp"
#define PFM_PARSER_IMPLEMENTATION
#include "parsers/pfmparser.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb/stb_image_write.h"


/**
 * @brief Return the file extension of the input string or empty string if not valid
 */
std::string string_get_file_extensions(const std::string& filename, const std::string & pattern)
{
    size_t last = filename.find_last_of(pattern);
    if (last == std::string::npos) return "";
    return filename.substr(last); 
}

/**
 * @brief Compute a 2D slope histogram from a .obj Mesh
 * 
 * @param filename      OBJ path
 * @param size          Width of the 2D histogram image
 * @param histogram     Output histogram data
 * @return true         Wavefront mesh successfully loaded 
 * @return false        An error occurred while loading
 */
bool histogram_from_mesh(const std::string & filename, const int size, std::vector<float> & histogram);

/**
 * @brief Compute a 2D slope histogram from a .pfm slope map
 * 
 * @param filename      PFM path
 * @param size          Width of the 2D histogram image
 * @param histogram     Output histogram data
 * @return true         PFM file successfully loaded 
 * @return false        An error occurred while loading
 */
bool histogram_from_slopemap(const std::string & filename, const int size, std::vector<float> & histogram);

/**
 * @brief Retrieve the NDF from the header file descriptor
 * 
 * @param distribdesc               The ndf description struct
 * @return MicrofacetDistribution*  A pointer to the NDF, nullptr if unknown
 */
MicrofacetDistribution* retrieve_normal_distribution_function(const DistribParameters & distribdesc);

/**
 * @brief Plot the slope distribution between [-pi;pi]^2
 * 
 * @param output_distrib                filename of the output image
 * @param MicrofacetDistribution*       The distribution pointer
 * @param width                         width of the output image
 */
void plot_distribution_p22(const std::string & output_distrib, const MicrofacetDistribution* ndfptr, int width);



int main(int argc, char* argv[])
{
    /* Parsing command line arguments */
    std::string arg_input_file;         command_parse_string(   &arg_input_file         , ""    , "input"       , "Wavefront Mesh (.obj) or slope map (.pfm)"   , true);
    int         arg_image_size;         command_parse_integer(  &arg_image_size         , 128   , "image-size"  , "Width of the slope map"                      , true);
    std::string arg_output_histogram;   command_parse_string(   &arg_output_histogram   , ""    , "histogram"   , "Output 2D slope histogram (in .pfm format)"  , true);
    // Analytic plot    
    std::string arg_distrib_header;     command_parse_string(   &arg_distrib_header     , ""    , "distrib"     , "name of the slope distribution"              , false);
    std::string arg_output_distrib;     command_parse_string(   &arg_output_distrib     , ""    , "out-distrib" , "name of the ouput analytic distribution"     , false);

    if(!command_parse(argc,argv))
    {
        command_print_usage();
        command_print_errors();
        return(1);
    }

    bool isMesh = false;

    std::string file_extension = string_get_file_extensions(arg_input_file,".");
    if(file_extension == ".obj")
    {
        std::cout << "Mesh !" << std::endl;
        isMesh=true;
    }
    else if(file_extension !=".pfm")
    {
        std::cout << "Error : Format is incorrect. (.obj or .pfm requested) " << std::endl;
    }

    std::vector<float> slope_histogram;

    if(isMesh)
    {
        if(histogram_from_mesh(arg_input_file,arg_image_size,slope_histogram))
        {
            pfmparser_write_grayscale_file(arg_output_histogram.c_str(), slope_histogram.data(), arg_image_size, arg_image_size);
        }
    }
    else 
    {
        if(histogram_from_slopemap(arg_input_file,arg_image_size,slope_histogram))
        {
            pfmparser_write_grayscale_file(arg_output_histogram.c_str(), slope_histogram.data(), arg_image_size, arg_image_size);
        }
    }


    /* Plotting analytic if enabled */
    if(! arg_distrib_header.empty())
    {
        DistribParameters   desc_distrib;
        bool status = parse_distribution_file(arg_distrib_header, &desc_distrib);
        if(!status)
        {
            std::cout << "Error while parsing header file" << std::endl;
            return(0);
        }
        
        MicrofacetDistribution *ndfptr = retrieve_normal_distribution_function(desc_distrib);
        plot_distribution_p22(arg_output_distrib, ndfptr, arg_image_size);

        delete ndfptr;
    }

    return(0);
}


/**
 * @brief Compute a 2D slope histogram from a .obj Mesh
 * 
 * @param filename      OBJ path
 * @param size          Width of the 2D histogram image
 * @param histogram     Output histogram data
 * @return true         Wavefront mesh successfully loaded 
 * @return false        An error occurred while loading
 */
bool histogram_from_mesh(const std::string & filename, const int size, std::vector<float> & histogram)
{
    //=======================================================================================
    //=== Loading the surface file
    //=======================================================================================  
    std::vector<Vec3f>      buffer_vertices;
    std::vector<uint32_t>   buffer_indices;
    AABB                    mesh_aabb;
    if( !EmbreeUtil::load_mesh_data(filename, &buffer_vertices, &buffer_indices, &mesh_aabb) )
    {
        std::cout << "Error : Surface mesh didn't load correctly." << std::endl;
        return false;
    }

    int nof_triangles = ((int) buffer_indices.size()) / 3;

    size_t index=0;
    std::vector<Vec2f> slopes(nof_triangles);
    for(size_t triangle_id=0; triangle_id<slopes.size(); triangle_id++)
    {
        Vec3f v0 = buffer_vertices[buffer_indices[index+0]];
        Vec3f v1 = buffer_vertices[buffer_indices[index+1]];
        Vec3f v2 = buffer_vertices[buffer_indices[index+2]];

        Vec3f edge1 = v1-v0;
        Vec3f edge2 = v2-v0;

        Vec3f normal = normalize_3f(cross_3f(edge1,edge2));

        slopes[triangle_id] = Vec2f(-normal.x / normal.z, -normal.y / normal.z);
        index+=3;
    } 

    histogram.clear();
    histogram.resize(size*size,0.f);

    int pix = 0;
    for(int i=0; i<slopes.size(); i++)
    {
        //-- retrieve slope
        float slope_x = slopes[i].x;
        float slope_y = slopes[i].y;
        slope_x /= static_cast<float>(m_pi);
        slope_y /= static_cast<float>(m_pi);
        //-- scaling it between 0 and 1
        slope_x = 0.5f+0.5f*slope_x;
        slope_y = 0.5f+0.5f*slope_y;
        //-- now get histogram position
        int bin_x = static_cast<int>(std::floor(slope_x * size));
        int bin_y = static_cast<int>(std::floor(slope_y * size));

        //-- now check if out of bound
        if(bin_x < 0 || bin_x >= size)
        {
            std::cout << "out_of_bound X" << std::endl;
            continue;
        }
        
        if(bin_y < 0 || bin_y >= size)
        {
            std::cout << "out_of_bound Y" << std::endl;
            continue;
        }

        int index = bin_y * size + bin_x;
        histogram[index] += 1.f;
    }

    for(int i=0; i<size*size; i++)
    {
        histogram[i] /= nof_triangles;
    }

    return true;
}

/**
 * @brief Compute a 2D slope histogram from a .pfm slope map
 * 
 * @param filename      PFM path
 * @param size          Width of the 2D histogram image
 * @param histogram     Output histogram data
 * @return true         PFM file successfully loaded 
 * @return false        An error occurred while loading
 */
bool histogram_from_slopemap(const std::string & filename, const int size, std::vector<float> & histogram)
{
    /* Loading the normal map */
    int width, height, channels;
    const float* slope_map = pfmparser_load_rgb_file(filename.c_str(),&width,&height);
    if(slope_map == nullptr)
    {
        std::cout << "Error while opening the file" << std::endl;
        return(false);
    }

    histogram.clear();
    histogram.resize(size*size,0.f);

    int pix = 0;
    for(int i=0; i<width*height; i++)
    {
        //-- retrieve slopes
        float slope_x = slope_map[pix+0];
        float slope_y = slope_map[pix+1];
        pix+=3; //RGB image but B is not used

        //-- scaling slope
        slope_x /= static_cast<float>(m_pi);
        slope_y /= static_cast<float>(m_pi);
        //-- scaling it between 0 and 1
        slope_x = 0.5f+0.5f*slope_x;
        slope_y = 0.5f+0.5f*slope_y;
        //-- now get histogram position
        int bin_x = static_cast<int>(std::floor(slope_x * size));
        int bin_y = static_cast<int>(std::floor(slope_y * size));

        //-- now check if out of bound
        if(bin_x < 0 || bin_x >= size)
        {
            std::cout << "out_of_bound X" << std::endl;
            continue;
        }
        
        if(bin_y < 0 || bin_y >= size)
        {
            std::cout << "out_of_bound Y" << std::endl;
            continue;
        }

        int index = bin_y * size + bin_x;
        histogram[index] += 1.f;
    }
    /* Normalize */
    for(int i=0; i<size*size; i++)
    {
        histogram[i] /= width * height;
    }

    return(true);
}

/**
 * @brief Retrieve the NDF from the header file descriptor
 * 
 * @param distribdesc               The ndf description struct
 * @return MicrofacetDistribution*  A pointer to the NDF, nullptr if unknown
 */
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

/**
 * @brief Plot the slope distribution between [-pi;pi]^2
 * 
 * @param output_distrib                filename of the output image
 * @param MicrofacetDistribution*       The distribution pointer
 * @param width                         width of the output image
 */
void plot_distribution_p22(const std::string & output_distrib, const MicrofacetDistribution* ndfptr, int width)
{
    std::vector<float> slope_distrib(width*width, 0.f);
    for(int i=0; i<width; i++)
    {
        for(int j=0; j<width; j++)
        {
            float x = i/static_cast<float>(width); 
            float y = j/static_cast<float>(width); 
			// axis between -1 and 1
			y = y * 2.f - 1.f;
			x = x * 2.f - 1.f;
			// axis between -pi and +pi
			y *= m_pi;
			x *= m_pi;

            float x_sqr = x*x;
            float y_sqr = y*y;

            slope_distrib[j*width + i] =  ndfptr->P22(x,y);
        }
    }
    pfmparser_write_grayscale_file(output_distrib.c_str(), slope_distrib.data(), width, width);
}
