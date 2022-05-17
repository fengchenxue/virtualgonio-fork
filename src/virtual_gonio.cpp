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

//: # Virtual Gonioreflectometer
//: Dependencies :
//: * tinyobjloader to import wavefront mesh format (.obj)
//: * embree        to raytrace the surface mesh
//:
//: Description :
//: `virtual_gonio` is a command line program which measures reflectance of a generated surface (output of `distribution_to_surface`)
//: 
//: `virtual_gonio` usage :
//:~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~bash
//: virtual_gonio : 
//:      required : --filename        < STRING: Distribution file (.txt) describing the NDF to measure >
//:      required : --surface         < STRING: Mesh file containing the generated surface (WaveFront format .obj) >
//:      required : --material        < STRING: Material description file (.txt) describing the surface material (conductor, mirror, etc.) >
//:      required : --output          < STRING: Output filename >
//:      required : --theta-i         < FLOAT: Studied incidence $\theta_i$ >
//:      required : --phi-i           < FLOAT: Studied incidence $\phi_i$ >
//:      optional : --sensor-precis   < INT: Precision of the virtual gonioreflectometer (in range [1;4]) >
//:      optional : --samples         < INT: Number of samples per triangles > 
//:~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//:

//-- Cpp Headers -----------------------------
#include <iostream>                     //- std:: string
#include <fstream>                      //- std:: ifstream
#include <sstream>                      //- std:: istringstream
#include <string>                       //- std:: getline
#include <vector>                       //- std:: vector
#include <random>                       //- std:: random_device, mtl19937, uniform_random_distribution 
#include <unordered_map>                //- std:: unordered_map
//-- Gonio Helper Library --------------------
#define MATH_PRINT
#include "Math.hpp"                     //- Math Library
#include "Microfacet.hpp"               //- Microfacet Distributions Library
#include "SmoothBSDF.hpp"               //- Simple Bidirectionals Distributions Function Library
#include "IOR.hpp"                      //- Indices of Refraction Lookup helpers
#include "EmbreeHelpers.hpp"

#include "GonioSensor.hpp"
//-- Ressources path -------------------------
#include "module_internal.hpp"          //- path to IOR ressources
//-- Parsers ---------------------------------
#define  ARGV_PARSER_IMPLEMENTATION
#include "parsers/ARGVParser.hpp"       //- Command line parser
#include "parsers/DistribParser.hpp"    //- Distrib/Material parser
//--------------------------------------------

std::string string_remove_last_of(const std::string& filename, const std::string & pattern)
{
    size_t last = filename.find_last_of(pattern);
    if (last == std::string::npos) return filename;
    return filename.substr(0, last); 
}

std::string string_keep_last_of(const std::string& filename, const std::string & pattern)
{
    size_t last = filename.find_last_of(pattern);
    if (last == std::string::npos) return filename;
    return filename.substr(last+1); 
}

//-- adapted from Peter Shirley's blog "New simple ray-box test from Andrew Kensler"
//-- https://psgraphics.blogspot.com/2016/02/new-simple-ray-box-test-from-andrew.html
bool intersect_aabb(const Vec3f &ro, const Vec3f & rd, const AABB & box, scalar & t) 
{ 
    scalar tmin = -m_infinity;
    scalar tmax = +m_infinity;

    for(int axis = 0; axis < 3; axis++)
    {
        scalar invD = 1.f / rd.at[axis];
        scalar t0 = (box.lower_bound.at[axis] - ro.at[axis]) * invD;
        scalar t1 = (box.upper_bound.at[axis] - ro.at[axis]) * invD;
        if(invD < 0.f)
            std::swap(t0,t1);
        tmin = t0 > tmin ? t0 : tmin;
        tmax = t1 < tmax ? t1 : tmax;
        if(tmax <= tmin)
            return(false);
    }

    t = tmin; 
    if(t < 0) 
    { 
        t = tmax; 
        if(t < 0) 
            return(false); 
    } 
    return(true);
} 


/**
 * @brief Create a BSDF from the material description file
 * 
 * @param bsdf_desc The material description struct
 * @return BSDF*    A pointer to the bsdf, nullptr if unknown
 */
BSDF* retrieve_facet_material(BSDFParameters bsdf_desc)
{
    BSDF* material = nullptr;
    switch(bsdf_desc.info)
    {
        case BSDFType::BxDF_MIRROR:
        {
            material = new Mirror();
        } break;

        case BSDFType::BxDF_LAMBERT:
        {
            material = new Lambertian(bsdf_desc.reflectance);                             
        } break;
        
        case BSDFType::BxDF_CONDUCTOR: 
        {
            Spectrum etaI, etaT, K;
            etaI = Spectrum( IOR::lookup_dielectric_ior(bsdf_desc.ior_exterior) );
            IOR::lookup_conductor_ior(INDEX_OF_REFRACTION_DIRECTORY + bsdf_desc.material + ".eta.spd" , &etaT);
            IOR::lookup_conductor_ior(INDEX_OF_REFRACTION_DIRECTORY + bsdf_desc.material + ".k.spd"   , &K);
            material = new Conductor(etaI,etaT,K);                                  
        } break;

        case BSDFType::BxDF_DIELECTRIC:
        {
            scalar int_ior, ext_ior;
            ext_ior = IOR::lookup_dielectric_ior(bsdf_desc.ior_exterior);
            int_ior = IOR::lookup_dielectric_ior(bsdf_desc.ior_interior);
            material = new Dielectric(int_ior, ext_ior);
        } break;
        case BSDFType::BxDF_NONE:
        default: 
        {
            material = nullptr;
        } break;
    }
    return(material);
}


/**
 * @brief BSDF Acquisition Function 
 * 
 *  * PseudoCode :
 * --------------------------------------------
 *  For s in 0..NbRays
 *  |  setup the origin point (middle plane)
 *  |  setup the ray
 *  |  raytrace()
 *  |  if(hit)
 *  |  {
 *  |  |  While(scattering_level < max)
 *  |  |  |  sample_bsdf() 
 *  |  |  |  setup_output_ray() 
 *  |  |  |  raytrace()
 *  |  |  |  if(!hit)
 *  |  |  |  |   write_value_to_sensor()
 *  |  |  |  else
 *  |  |  |  |   setup_inner_ray()
 *  |  |  EndWhile
 *  |  }
 *  EndFor   
 *  write_data_multiple_scattering()      
 *  clean_sensor() 
 * 
 * @param sensor                The spherical sensor
 * @param scene                 The Embree scene containing the surface
 * @param scene_bounding_box    The surface bounding box
 * @param material              The surface facets material
 * @param filename              The filepath of the generated file
 * @param theta_i               The incident theta angle \f$ \theta_i \f$
 * @param phi_i                 The incident phi angle \f$ \phi_i \f$
 * @param samples               The number of rays launched
 */
void capture_multiple_scattering(GonioSensor & sensor, const RTCScene & scene, const AABB & scene_bounding_box, BSDF * material, const std::string filename, const float theta_i, const float phi_i, const int samples)
{
    std::default_random_engine re;
    std::uniform_real_distribution<float> prng(0.f, 1.f);
    int maxScatteringDepth = 100;

    const Vec2f mesh_size = Vec2f(scene_bounding_box.size().x, scene_bounding_box.size().y);
    const float middle_plane = 0.5f * (scene_bounding_box.lower_bound.z + scene_bounding_box.upper_bound.z);

    AABB bounding_box_expanded;
    bounding_box_expanded.expand(scene_bounding_box);
    bounding_box_expanded.add_margin();

    /* incoming ray */
    const Vec3f incoming_ray = Conversion::polar_to_cartesian(theta_i,phi_i); 
    Vec3f ro; //-- ray origin
    Vec3f rd; //-- ray direction
    Vec3f P; //-- intersection point position
    Vec3f N; //-- intersection point normal (facet geometric normal)
    
    int count = 0;
    for(int s=0; s<samples; s++)
    {
        /* setup ray origin $(\theta_o;\phi_o)$ */
        Vec3f start_point(
            scene_bounding_box.lower_bound.x + prng(re) * mesh_size.x,
            scene_bounding_box.lower_bound.y + prng(re) * mesh_size.y,
            middle_plane
        );

        Vec3f mido = start_point;
        Vec3f midd = incoming_ray;
        scalar t = -1;
        bool hit = intersect_aabb(mido,midd,bounding_box_expanded, t);
        if(!hit)
        {
            std::cout << "Failed to intersect the bounding box. Aborting.\n";
            break;
        }

        ro = mido + t * midd; 
        rd = -incoming_ray;
        Spectrum throughput(1.f);

        /* launch ray */
        struct RTCRayHit ray_hit = EmbreeUtil::raytrace(scene,ro,rd);
        /* if ray intersects a facet */
        if(EmbreeUtil::is_hit(ray_hit))
        {
            count++;
            int depth = 1;
            while(depth <= maxScatteringDepth)
            {
                /* get intersection data */
                P = EmbreeUtil::retrieve_position(ray_hit, ro, rd);
                N = EmbreeUtil::retrieve_normal(ray_hit);
                
                /* computing facet tangent frame */
                Frame3f tangent_frame(N);
                /* transform the input ray in the tangent frame */
                Vec3f wi = tangent_frame.world_to_local(-rd);
                /* sampling the bsdf to get the next direction and correctly offseting */
                float u1 = prng(re);
                float u2 = prng(re);
                Vec2f sample(u1,u2);
                Vec3f wo;

                Spectrum bsdf = material->sample(sample,wi,wo);
                if(bsdf.isZero())
                    break;

                throughput *= bsdf;

                /* transform the output direction in world space */
                rd = tangent_frame.local_to_world(wo);
                ro = P + N*m_eps_4f;

                /* launch the next ray */
                ray_hit = EmbreeUtil::raytrace(scene,ro,rd);
                /* if we leave the surface */
                if(!EmbreeUtil::is_hit(ray_hit)) 
                {
                    Vec3f output_direction = Frame3f::cartesian_to_spherical(rd); //-- return (radius,theta,phi)^t
                    scalar theta = output_direction.y; 
                    // phi is in range [-pi ; +pi] we need to put it in range [0;2pi]
                    scalar phi = output_direction.z;
                    phi = (phi<0.f) ? (phi+m_2_pi) : phi; 

                    if(depth == 1)
                    {
                        sensor.pushReflectiveL1(theta, phi, throughput);
                    }
                    else
                    {
                        sensor.pushReflectiveL2(theta, phi, throughput);
                    }                    
                    break;
                }
                depth++;
            }
        }
    }

    std::ofstream stream;
    stream.open(filename, std::ios_base::binary);
    if(stream.is_open())
    {
        sensor.writeReflectivePart(stream, count);
    }
    stream.close();
    sensor.clearSensors();
}


/**
 * @brief BSDF Acquisition Function in case of Dielectric material
 * 
 *  * PseudoCode :
 * --------------------------------------------
 *  For s in 0..NbRays
 *  |  setup the origin point (middle plane)
 *  |  setup the ray
 *  |  raytrace()
 *  |  if(hit)
 *  |  {
 *  |  |  While(scattering_level < max)
 *  |  |  |  sample_bsdf() 
 *  |  |  |  setup_output_ray() 
 *  |  |  |  raytrace()
 *  |  |  |  if(!hit)
 *  |  |  |  |   write_value_to_sensor()
 *  |  |  |  else
 *  |  |  |  |   setup_inner_ray()
 *  |  |  EndWhile
 *  |  }
 *  EndFor   
 *  write_data_multiple_scattering()      
 *  clean_sensor() 
 * 
 * @param sensor                The spherical sensor
 * @param scene                 The Embree scene containing the surface
 * @param scene_bounding_box    The surface bounding box
 * @param material              The surface facets material
 * @param filename              The filepath of the generated file
 * @param _theta_i              The incident theta angle \f$ \theta_i \f$
 * @param phi_i                 The incident phi angle \f$ \phi_i \f$
 * @param samples               The number of rays launched
 */
void capture_multiple_scattering_dielectric(GonioSensor & sensor, const RTCScene & scene, const AABB & scene_bounding_box, BSDF * material, const std::string filename, const float theta_i, const float phi_i, const int samples)
{
    std::default_random_engine re;
    std::uniform_real_distribution<float> prng(0.f, 1.f);
    int maxScatteringDepth = 100;

    const Vec2f mesh_size = Vec2f(scene_bounding_box.size().x, scene_bounding_box.size().y);
    const float middle_plane = 0.5f * (scene_bounding_box.lower_bound.z + scene_bounding_box.upper_bound.z);

    AABB bounding_box_expanded;
    bounding_box_expanded.expand(scene_bounding_box);
    bounding_box_expanded.add_margin();

    float _theta_i = theta_i;
    bool lit_from_below = false;

    // === 2 times: first from above, second from below
    for(int r = 0; r < 2; r++) 
    {
        /* incoming ray */
        const Vec3f incoming_ray = Conversion::polar_to_cartesian(_theta_i,phi_i); 
        Vec3f ro; //-- ray origin
        Vec3f rd; //-- ray direction
        Vec3f P; //-- intersection point position
        Vec3f N; //-- intersection point normal (facet geometric normal)
        
        int count = 0;
        for(int s=0; s<samples; s++)
        {
            /* setup ray origin $(\theta_o;\phi_o)$ */
            Vec3f start_point(
                scene_bounding_box.lower_bound.x + prng(re) * mesh_size.x,
                scene_bounding_box.lower_bound.y + prng(re) * mesh_size.y,
                middle_plane
            );

            Vec3f mido = start_point;
            Vec3f midd = incoming_ray;
            scalar t = -1;
            bool hit = intersect_aabb(mido,midd,bounding_box_expanded, t);
            if(!hit)
            {
                std::cout << "Failed to intersect the bounding box. Aborting.\n";
                break;
            }

            ro = mido + t * midd; 
            rd = -incoming_ray;
            Spectrum throughput(1.f);

            /* launch ray */
            struct RTCRayHit ray_hit = EmbreeUtil::raytrace(scene,ro,rd);
            /* if ray intersects a facet */
            if(EmbreeUtil::is_hit(ray_hit))
            {
                count++;
                int depth = 1;
                while(depth <= maxScatteringDepth)
                {
                    /* get intersection data */
                    P = EmbreeUtil::retrieve_position(ray_hit, ro, rd);
                    N = EmbreeUtil::retrieve_normal(ray_hit);
                    /* computing facet tangent frame */
                    Frame3f tangent_frame(N);
                    /* transform the input ray in the tangent frame */
                    Vec3f wi = tangent_frame.world_to_local(-rd);
                    /* sampling the bsdf to get the next direction */
                    float u1 = prng(re);
                    float u2 = prng(re);
                    Vec2f sample(u1,u2);
                    Vec3f wo;
                    Spectrum bsdf = material->sample(sample,wi,wo);
                    /* if bsdf is zero we stop here */
                    if(bsdf.isZero())
                        break;
                    /* accumulating the throughput */
                    throughput *= bsdf;
                    /* transforming the output direction in world space */
                    rd = tangent_frame.local_to_world(wo);

                    // === revert normal if change in the surface side
                    if(Frame3f::cos_theta(wo) < 0.0)
                        N *= -1.f;

                    ro = P + N*m_eps_4f;
                    /* launch the next ray */
                    ray_hit = EmbreeUtil::raytrace(scene,ro,rd);
                    /* if we leave the surface */
                    if(!EmbreeUtil::is_hit(ray_hit)) 
                    {
                        /* we retrieve theta and phi */
                        Vec3f output_direction = Frame3f::cartesian_to_spherical(rd); //-- return (radius,theta,phi)^t
                        scalar theta = output_direction.y; 
                        // phi is in range [-pi ; +pi] we need to put it in range [0;2pi]
                        scalar phi = output_direction.z;
                        phi = (phi<0.f) ? (phi+m_2_pi) : phi; 

                        if(!lit_from_below && (theta <= m_pi_2)) 
                        {
                            if(depth == 1)  {sensor.pushReflectiveL1(theta, phi, throughput);}
                            else            {sensor.pushReflectiveL2(theta, phi, throughput);}
                        }
                        else if(!lit_from_below && (theta > m_pi_2))
                        {
                            if(depth == 1)  {sensor.pushRefractiveL1(m_pi-theta, phi, throughput);}
                            else            {sensor.pushRefractiveL2(m_pi-theta, phi, throughput);}
                        }
                        else if(lit_from_below && (theta > m_pi_2))
                        {
                            if(depth == 1)  {sensor.pushReflectiveL1(m_pi-theta, phi, throughput);}
                            else            {sensor.pushReflectiveL2(m_pi-theta, phi, throughput);}
                        }
                        else if(lit_from_below && (theta <= m_pi_2))
                        {
                            if(depth == 1)  {sensor.pushRefractiveL1(theta, phi, throughput);}
                            else            {sensor.pushRefractiveL2(theta, phi, throughput);}
                        }
                        break;
                    }
                    depth++;
                }
            }
        }

        std::ofstream stream;
        stream.open(filename, std::ios_base::binary | std::ios_base::app);
        if(stream.is_open())
        {
            sensor.writeReflectivePart(stream, count);
            sensor.writeRefractivePart(stream, count);
        }
        stream.close();
        sensor.clearSensors();
        _theta_i = m_pi - theta_i;
        lit_from_below = true;
    }
}

//=======================================================================================
//=== Main Entry 
//=======================================================================================
//= The main entry function is organized as follows :
//= * Parsing the command line argument
//= * Parsing the Distribution file
//= * Parsing the Material file
//= * Loading the Surface mesh
//= * Preparing Embree
//= * Creating the surface material
//= * Creating the sensor
//= * Writing the output file header (distrib, material, sensor informations)
//= * Capture the surface bsdf
//=======================================================================================
int main(int argc, char* argv[])
{
    //=======================================================================================
    //=== Parsing Arguments
    //======================================================================================= 
    std::string arg_filename;   command_parse_string(&arg_filename  , ""    , "filename"         , "Distribution file (.txt)"                                               , true  );
    std::string arg_surface;    command_parse_string(&arg_surface   , ""    , "surface"          , "Mesh file containing the generated surface (WaveFront format .obj)"     , true  );
    std::string arg_material;   command_parse_string(&arg_material  , ""    , "material"         , "Material file (.txt)"                                                   , true  );
    std::string arg_output;     command_parse_string(&arg_output    , ""    , "output"           , "Output filename (.txt)"                                                 , true  );    
    float arg_theta_i;          command_parse_float(&arg_theta_i    , 0.f   , "theta-i"          , "Studied incidence : theta_i  (in radians)"                              , true  );
    float arg_phi_i;            command_parse_float(&arg_phi_i      , m_pi_2, "phi-i"            , "Studied incidence : phi_i    (in radians)"                              , true  );    
    
    int arg_sensor;             command_parse_integer(&arg_sensor   ,  1    , "sensor-precis"    , "Precision of the virtual gonioreflectometer (in range [1;4])"        , false );
    int arg_samples;            command_parse_integer(&arg_samples  ,  5    , "samples"          , "Number of samples per triangles"                                     , false );

    if(!command_parse(argc,argv))
    {
        command_print_usage();
        command_print_errors();
        return(1);
    }

    arg_samples = Real::clamp(arg_samples, 5, 256);
    arg_sensor = Real::clamp(arg_sensor,0,4);

    arg_theta_i = Real::clamp(arg_theta_i,0.f,m_pi_2);
    arg_phi_i = Real::clamp(arg_phi_i,0.f,m_2_pi);

    std::string distribution_file = arg_filename;
    std::string material_file = arg_material;
    std::string surface_file = arg_surface;

    //=======================================================================================
    //=== Parsing DistributionFile
    //=== |   retrieve the requested NDF
    //=== |   retrieve the requested BSDF
    //======================================================================================= 
    DistribParameters distrib_desc; 
    if( !parse_distribution_file( distribution_file , &distrib_desc) )
    {
        std::cout << "Error : Distribution file is not correct" << std::endl;
        exit(1);
    }
    
    BSDFParameters bsdf_desc; 
    if( !parse_material_file( material_file , &bsdf_desc) )
    {
        std::cout << "Error : Material file is not correct" << std::endl;
        exit(-1);
    }
    

    //=======================================================================================
    //=== Loading the surface file
    //=======================================================================================  
    std::vector<Vec3f>      buffer_vertices;
    std::vector<uint32_t>   buffer_indices;
    AABB                    mesh_aabb;
    if( !EmbreeUtil::load_mesh_data(surface_file, &buffer_vertices, &buffer_indices, &mesh_aabb) )
    {
        std::cout << "Error : Surface mesh didn't load correctly." << std::endl;
        exit(-1);
    }

    int nof_triangles = ((int) buffer_indices.size()) / 3;
    //=======================================================================================
    //=== Setup Embree device and geometry
    //=======================================================================================  
    RTCDevice device = EmbreeUtil::create_device();
    if( device == nullptr )
    {
        std::cout << "Error : Embree device is not initialiazed." << std::endl; 
        exit(-1);
    }

    RTCScene scene = EmbreeUtil::initialize_scene_geometry(device,buffer_vertices,buffer_indices);
    EmbreeUtil::commit_scene(scene);

    //=======================================================================================
    //=== Computations 
    //=== |   creating the surface material
    //=== |   creating the sensor
    //=== |   writing the output file header 
    //=== |   capturing the surface bsdf
    //======================================================================================= 
    //=======================================================================================  

    BSDF* material = retrieve_facet_material(bsdf_desc);
    if(material == nullptr)
    {
        std::cout << "Error : Material is not known." << std::endl;
        exit(-1);
    }

    if(bsdf_desc.info == BSDFType::BxDF_DIELECTRIC) // === transparent material
    {
        GonioSensor sensor(arg_sensor);

        std::string header_output_name = string_remove_last_of(arg_output,"_") + "_header.txt";
        write_sensor_header(header_output_name, distrib_desc, bsdf_desc);    
        
        capture_multiple_scattering_dielectric(sensor, scene, mesh_aabb, material, arg_output, arg_theta_i, arg_phi_i,  arg_samples * nof_triangles);
    }
    else{       // === opaque material
        GonioSensor sensor(arg_sensor);

        std::string header_output_name = string_remove_last_of(arg_output,"_") + "_header.txt";
        write_sensor_header(header_output_name, distrib_desc, bsdf_desc);    
        
        capture_multiple_scattering(sensor, scene, mesh_aabb, material, arg_output, arg_theta_i, arg_phi_i,  arg_samples * nof_triangles);
    }

    // Remove full path from surface name :
    std::string surface_name = string_keep_last_of(arg_surface,"/");
    printf("# Measured (%.2f;%.2f) incidence from surface %s.\n", arg_theta_i, arg_phi_i, surface_name.c_str());

    //=======================================================================================
    //=== Cleaning states and export
    //=======================================================================================  
    delete material;
    EmbreeUtil::release_scene(scene);
    EmbreeUtil::release_device(device);
    buffer_indices.clear();
    buffer_vertices.clear();
    return(0);
}
