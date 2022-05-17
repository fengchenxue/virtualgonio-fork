#ifndef _DISTRIB_PARSER_H_
#define _DISTRIB_PARSER_H_

//--------------------------------------------
//-- Cpp Headers -----------------------------
#include <iostream> //- std:: string
#include <fstream>  //- std:: ifstream
#include <sstream>  //- std:: istringstream
#include <string>   //- std:: getline
#include <vector>   //- std:: vector
#include <cassert>  //- std:: vector

//--------------------------------------------
//-- Enum Masks ------------------------------
enum class DISTRIBType
{
    D_NONE      = (  0 ),
    D_BECKMANN  = (1<<1),
    D_GGX       = (1<<2),
    D_STD       = (1<<3),
    D_USER      = (1<<4)
};

enum class BSDFType
{
    BxDF_NONE        = (  0 ),
    BxDF_MIRROR      = (1<<1),
    BxDF_LAMBERT     = (1<<2),
    BxDF_DIELECTRIC  = (1<<3),
    BxDF_CONDUCTOR   = (1<<4)
};

//--------------------------------------------
//-- Distribution Infos ----------------------
struct DistribParameters
{
    DISTRIBType         info    = DISTRIBType::D_NONE;
    std::vector<float>  dx;
    std::vector<float>  dy;
    float               alpha_x = -1.f;
    float               alpha_y = -1.f;
    float               gamma   = -1.f;
};

//--------------------------------------------
//-- BSDF Infos ------------------------------
struct BSDFParameters
{
    BSDFType        info            = BSDFType::BxDF_NONE;      //-- BSDF type (lambert, conductor, dielectric, microfacet based)
    std::string     material        = "Au";                     //-- Conductor (ex: Au, Al, Na, etc.)
    std::string     ior_exterior    = "air";                    //-- Dielectric ior (interior)
    std::string     ior_interior    = "air";                    //-- Dielectric ior (exterior)
    float           reflectance     = 1.f;                      //-- Lambertian surface albedo
};


//--------------------------------------------
//-- Distribution Infos ----------------------
bool is_distrib_ggx(std::string distrib_name)       {return(distrib_name  == "ggx"              || distrib_name  == "GGX");}
bool is_distrib_std(std::string distrib_name)       {return(distrib_name  == "std"              || distrib_name  == "STD");}
bool is_distrib_user(std::string distrib_name)      {return(distrib_name  == "userdistribution" || distrib_name  == "UserDistribution");}
bool is_distrib_beckmann(std::string distrib_name)  {return(distrib_name  == "beckmann"         || distrib_name  == "Beckmann");}

bool is_bsdf_diffuse(std::string bsdf_name)         {return( bsdf_name == "lambertian"      || bsdf_name == "diffuse"   );}
bool is_bsdf_mirror(std::string bsdf_name)          {return( bsdf_name == "perfectMirror"   || bsdf_name == "mirror"    );}
bool is_bsdf_dielectric(std::string bsdf_name)      {return( bsdf_name == "dielectric"                                  );}
bool is_bsdf_conductor(std::string bsdf_name)       {return( bsdf_name == "conductor"                                   );}


bool parse_distribution_header(std::ifstream & fs, DistribParameters * distrib)
{
    bool success = true;
    std::string linebuffer, name_of_distribution, current_word;
    

    std::getline(fs,linebuffer);
    std::istringstream iss(linebuffer);
    iss >> name_of_distribution; iss.clear();

    if( is_distrib_beckmann(name_of_distribution)   ||
        is_distrib_ggx(name_of_distribution)        ||
        is_distrib_std(name_of_distribution)        )
    {
        /* read word */ 
        std::getline(fs,linebuffer); 
        iss = std::istringstream(linebuffer);
        iss >> current_word; 

        if(current_word == "DX") { iss>>distrib->alpha_x; } else { std::cout << "Error while reading DX" << std::endl; success=false; }
        iss.clear();

        /* read word */ 
        std::getline(fs,linebuffer); 
        iss = std::istringstream(linebuffer);
        iss >> current_word; 

        if(current_word == "DY") { iss>>distrib->alpha_y; } else { std::cout << "Error while reading DY" << std::endl; success=false; }
        iss.clear();
        
        if(is_distrib_std(name_of_distribution))
        {
            distrib->info = DISTRIBType::D_STD;

            /* read word */ 
            std::getline(fs,linebuffer); 
            iss = std::istringstream(linebuffer);
            iss >> current_word; 

            if(current_word == "gamma") { iss>>distrib->gamma; } else { std::cout << "Error while reading Gamma" << std::endl; success=false; }
            iss.clear();
        }
        else if(is_distrib_ggx(name_of_distribution))
        {
            distrib->info = DISTRIBType::D_GGX;
        }
        else if(is_distrib_beckmann(name_of_distribution))
        {
            distrib->info = DISTRIBType::D_BECKMANN;
        }
    }
    else if(is_distrib_user(name_of_distribution))
    {
        distrib->info = DISTRIBType::D_USER;

        float value = 0.f;
        std::getline(fs,linebuffer); 
        iss = std::istringstream(linebuffer);
        iss >> current_word; 
        if( "DX" == current_word )
        {
            while (!iss.eof())
            {
                iss >> value;
                distrib->dx.push_back(value);
            }
        }
        else
        {
            std::cout << "Error while reading DX\n" << std::endl;
            success=false;
        }
        iss.clear();

        distrib->dy.reserve( distrib->dx.size() );

        std::getline(fs,linebuffer); 
        iss = std::istringstream(linebuffer);
        iss >> current_word; 
        if( "DY" == current_word )
        {
            while(!iss.eof())
            {
                iss >> value;
                distrib->dy.push_back(value);
            }
        }
        else
        {
            std::cout << "Error while reading DY\n" << std::endl;
            success=false;
        }
        iss.clear();
    }
    else
    {
        distrib->info = DISTRIBType::D_NONE;
        std::cout << "Error : Unknown distribution name\n" << std::endl;
        success=false;
    }
    return(success);
}

bool parse_material_line(std::ifstream & fs, BSDFParameters* bsdf)
{
    bool success = true;

    std::string linebuffer, name_of_bsdf;
    std::getline(fs,linebuffer);
    std::istringstream iss(linebuffer);

    iss >> name_of_bsdf; iss.clear();

    if(is_bsdf_mirror(name_of_bsdf))
    {
        bsdf->info = BSDFType::BxDF_MIRROR;
    }
    else if(is_bsdf_diffuse(name_of_bsdf))
    {
        bsdf->info = BSDFType::BxDF_LAMBERT;
        iss >> bsdf->reflectance;
    }
    else if(is_bsdf_dielectric(name_of_bsdf))
    {
        bsdf->info = BSDFType::BxDF_DIELECTRIC;
        iss >> bsdf->ior_interior >> bsdf->ior_exterior;
    }
    else if(is_bsdf_conductor(name_of_bsdf))
    {
        bsdf->info = BSDFType::BxDF_CONDUCTOR;
        iss >> bsdf->material;
    }
    else 
    {
        std::cout << "Failed to read the BSDF name" << std::endl;
        success = false;
    }

    return(success);
}


bool parse_distribution_file(const std::string & filename, DistribParameters* distrib)
{
    bool success = true;
    std::ifstream fs;
    
    fs.open(filename.c_str());
    if(!fs.is_open()) 
    {
        std::cout << "Failed to read the input distribution file" << std::endl;
        return(false);
    }

    success = parse_distribution_header(fs,distrib);    
    fs.close();
    return(success);
}

bool parse_material_file(const std::string & filename, BSDFParameters* bsdf)
{
    bool success = true;
    std::ifstream fs;
    std::string linebuffer, name_of_distribution, current_word;

    fs.open(filename.c_str());
    if(!fs.is_open()) 
    {
        std::cout << "Failed to read the input material file" << std::endl;
        return(false);
    }

    success = parse_material_line(fs,bsdf);
    fs.close();
    return(success);
}

bool parse_distribution_file(const std::string & filename, DistribParameters* distrib, BSDFParameters* bsdf)
{
    bool success = true;
    std::ifstream fs;
    std::string linebuffer, name_of_distribution, current_word;

    fs.open(filename.c_str());
    if(!fs.is_open()) 
    {
        std::cout << "Failed to read the input distribution file" << std::endl;
        return(false);
    }

    // std::string version;
    // fs >> version;

    success = parse_distribution_header(fs,distrib);
    if(!success)
    {
        std::cout << "Error while reading distribution, abort reading BSDF" << std::endl;
        fs.close();
        return(success);
    }

    success = parse_material_line(fs,bsdf);   
    if(!success)
    {
        std::cout << "Error while reading material : " << filename << std::endl;
    }

    fs.close();
    return(success);
}

bool parse_distribution_file(const std::string & filename, DistribParameters* distrib, BSDFParameters* bsdf, std::vector<std::pair<std::string, std::string> > &directions)
{
    bool success = true;
    std::ifstream fs;
    std::string linebuffer, name_of_distribution, current_word;

    fs.open(filename.c_str());
    if(!fs.is_open())
    {
        std::cout << "Failed to read the input distribution file" << std::endl;
        return(false);
    }

    // std::string version;
    // fs >> version;

    success = parse_distribution_header(fs,distrib);
    if(!success)
    {
        std::cout << "Error while reading distribution, abort reading BSDF" << std::endl;
        fs.close();
        return(success);
    }

    success = parse_material_line(fs,bsdf);
    if(!success)
    {
        std::cout << "Error while reading material : " << filename << std::endl;
    }

    // === read input directions
    std::string line, theta, phi;
    std::istringstream iss;
    while ( getline (fs,line) )
    {
    	iss = std::istringstream(line);
    	iss >> theta;
    	iss >> phi;
    	directions.push_back(std::pair<std::string,std::string>(theta,phi));
    }

    fs.close();
    return(success);
}

void write_sensor_header(const std::string & filename, const DistribParameters & distrib, const BSDFParameters & bsdf)
{
    std::ofstream stream;
    stream.open(filename, std::ios_base::out);
    {
        // stream << "v1" << std::endl;
        //-- studied distribution surface infos 
        switch(distrib.info)
        {
            case DISTRIBType::D_BECKMANN:
            {
                stream << "beckmann" << std::endl;
                stream << "DX " << distrib.alpha_x << std::endl;
                stream << "DY " << distrib.alpha_y << std::endl;
            } break;

            case DISTRIBType::D_GGX:
            {
                stream << "ggx" << std::endl;
                stream << "DX " << distrib.alpha_x << std::endl;
                stream << "DY " << distrib.alpha_y << std::endl;
            } break;

            case DISTRIBType::D_STD: 
            {
                stream << "std"     << std::endl;
                stream << "DX "     << distrib.alpha_x << std::endl;
                stream << "DY "     << distrib.alpha_y << std::endl;
                stream << "gamma "  << distrib.gamma   << std::endl;
            } break;

            case DISTRIBType::D_USER:
            {
                stream << "userdistribution" << std::endl;
                stream << "DX"; 
                for(size_t i=0; i<distrib.dx.size(); i++) {stream << " " << distrib.dx[i];}
                stream << std::endl;

                stream << "DY"; 
                for(size_t i=0; i<distrib.dy.size(); i++) {stream << " " << distrib.dy[i];}
                stream << std::endl;
            } break;

            case DISTRIBType::D_NONE:
            default:
            {
                std::cout << "Error, Studied distribution surface is unknown. abort." << std::endl;
                stream.close();
                exit(1);
            } break;
        }

        //-- requested material infos
        switch(bsdf.info)
        {
            case BSDFType::BxDF_LAMBERT:
            {
                stream << "lambertian ";
                stream << bsdf.reflectance << std::endl;
                
            } break;

            case BSDFType::BxDF_MIRROR:
            {
                stream << "mirror" << std::endl;
            } break;

            case BSDFType::BxDF_CONDUCTOR:
            {
                stream << "conductor ";
                stream << bsdf.material << std::endl;
            } break;

            case BSDFType::BxDF_DIELECTRIC:
            {
                stream << "dielectric ";
                stream << bsdf.ior_interior << " ";
                stream << bsdf.ior_exterior << std::endl;
            } break;

            case BSDFType::BxDF_NONE:
            default: 
            {
                std::cout << "Error, Requested material is unknown. abort." << std::endl;
                stream.close();
                exit(1);
            } break;
        }
    }
    stream.close();
}

bool parse_measured_bsdf_file(std::ifstream &fs, DistribParameters* distrib, BSDFParameters* bsdf)
{
    std::string linebuffer, version;
    std::getline(fs,linebuffer);
    std::istringstream iss(linebuffer);
    iss >> version; iss.clear();

    if(version == "v1") // ascii file
    {
        if(!parse_distribution_header(fs,distrib))
        {
            std::cout << "Error while reading distribution, abort reading." << std::endl;
            return(false);
        }

        if(!parse_material_line(fs,bsdf))
        {
            std::cout << "Error while reading material" << std::endl;
            return(false);
        }
    }
    else
    {
        std::cout << "Not implemented binary file yet" << std::endl;
        return(false);
    }
    return(true);
}


#endif/*_DISTRIB_PARSER_H_*/
