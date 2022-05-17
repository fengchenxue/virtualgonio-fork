//: # DISTRIBUTION_TO_SURFACE
//: 
//: `distribution_to_surface` usage :
//:~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~bash
//: distribution_to_surface :
//:     required:   --filename      < STRING: Input distribution file (.txt)  >
//:     required:   --output        < STRING: Output surface file (.obj) >
//:     required:   --statistics-dir< STRING: Path to a directory to print process data >
//:     required:   --statistics    < BOOLEAN: Generate temporary files for each iterations >
//:     optional:   --constraint    < STRING: Path to a surface heightmap (.png) >
//:     optional:   --height-limit  < DOUBLE: Maximal height of the generated surface >
//:     optional:   --patch-size    < INTEGER: Size of the generated surface >
//:     optional:   --iterations    < INTEGER: Number of steps during the generation process >
//:~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~


//-- Cpp Headers -------------------
#include <iostream>
#include <random>
//-- Parser ------------------------
#define ARGV_PARSER_IMPLEMENTATION
#include "parsers/ARGVParser.hpp"
#define FILE_UTILITY_IMPLEMENTATION
#include "parsers/FileUtilities.hpp"
//-- Reading distribution files ----
#include "parsers/DistribParser.hpp"
//-- SurfaceGenerator Helper Library
#include "modules/surfacegenlib/Math/Matrix.h"
#include "modules/surfacegenlib/Math/RandomGenerator.h"
#include "modules/surfacegenlib/Containers/Pair.h"
#include "modules/surfacegenlib/Geometry/VectorND.h"
// #include "modules/surfacegenlib/Geometry/CoordinateSystem.h"
#include "modules/surfacegenlib/Utility/Timer.h"
#include "modules/surfacegenlib/Math/GradInt2D/GradInt2D.h" 
#include "modules/surfacegenlib/ImageProcessing/MMorphology/MMorphology.h" 
#include "modules/surfacegenlib/Image/Image.h"
//-- Microfacet distributions ------
#include "Microfacet.hpp"

/**
 * @brief A simple logger
 */
static std::ostringstream g_log;

/**
 * @brief Create a normal distribution function from a descprition structure
 * @return MicrofacetDistribution* 
 */
MicrofacetDistribution* create_normal_distribution_function(const DistribParameters & desc);

//: Before reaching the main function, here are the two main parts (as forward declarations) of the surface generation program :
//: * `ComputeGradient` which compute the surface gradient by finite difference
void ComputeGradient(const CMatrixd &surface, CMatrixd &gx, CMatrixd &gy);

//: * `ModifyGradient` which performs facet swaps each iterations to converge to the requested normal distribution function
typedef CPair< CPoint2Dd , size_t > TGradPos;
void ModifyGradient(CMatrixd &gx, CMatrixd &gy,                             // The initial surface gradientmap
                    CMatrixd &gxe, CMatrixd &gye,                           // The current surface gradientmap
                    CMatrixd &gxn, CMatrixd &gyn,                           // The outputed surface gradientmap 
                    CArray2D<CPair<size_t,CStack<TGradPos> > >& listgrad,   // The gradient grid (a 2D map of stack of gradients)
                    double gradlim,                                         // The limit of gradient values
                    double stepgrid,                                        // Step size of the Gradient grid
                    size_t gridsize                                         // Size of the Gradient grid
                );   

//: ## MAIN ENTRY
//: The main program is organized as follows :
//: 1. Parsing the command line
//: 2. Sampling the requested NDF 
//: 3. Initialize the gradient data (constraint or integration)
//: 4. Setup the gradient grid
//: 5. Surface Generation (while exporting files when verbose is requested)
int main(int argc, char* argv[])
{
    //: Parsing command line arguments using ARGVParser.hpp
    std::string arg_filepath;       command_parse_string(   &arg_filepath           , ""    , "filename"        , "PFM filename without extension."                         , true);
    std::string arg_output;         command_parse_string(   &arg_output             , ""    , "output"          , "Surface output .obj file"                                , true);
    std::string arg_statistics_dir; command_parse_string(   &arg_statistics_dir     , ""    , "statistics-dir"  , "A statistic directory"                                   , true);
    bool arg_export_statistics;     command_parse_boolean(  &arg_export_statistics  , false , "statistics"      , "Generate temporary files (--no-statistics to disable)"   , true);

    std::string arg_constraint;     command_parse_string(   &arg_constraint         , ""    , "constraint"      , "Surface initiliaziation."            , false);
    int     arg_patch_size;         command_parse_integer(  &arg_patch_size         , 128   , "patch-size"      , "Size of the generated surface."      , false);
    int     arg_iterations;         command_parse_integer(  &arg_iterations         , 30    , "iterations"      , " Number of iterations used."         , false);
    double  arg_limit_height;       command_parse_double(   &arg_limit_height       , -1.0  , "height-limit"    , "Limit Height map values"             , false);

    if(!command_parse(argc,argv))
    {
        command_print_usage();
        command_print_errors();
        return(1);
    }

    //: Manage program variables

    int     patch_size = Real::clamp(arg_patch_size, 128, 16384);  
    int     n_of_iterations     = (arg_iterations);
    double  height_map_limit    = (arg_limit_height==-1.0) ? MAX_REAL_NUMBER : arg_limit_height;
    
    bool    constraints_enabled = (!arg_constraint.empty());
    bool    statistics_enabled  = arg_export_statistics;

    bool    bsave;
    MemoryManager_SetDefaultSizeChunk(CMEMORYCHUNK_1Go_DEFAULT_SIZE);

    //: Initialize the output surface <br >
    //: If a constraint image file is provided, initialize the surface with it then sample the requested NDF

    CMatrixd surface;
    int nrow = patch_size;
    int ncol = patch_size;

    if(constraints_enabled)
    {
        stbi_set_flip_vertically_on_load(true);
        int nrComponents;
        unsigned char* data = stbi_load(arg_constraint.c_str(), &ncol, &nrow, &nrComponents, 1);
        surface = CMatrixd(nrow,ncol);
        for(int p=0; p < nrow*ncol; p++)
        {
            surface(p) = double(data[p]/255.0);
        }
        stbi_image_free(data);          
    }
    
    //: Then :
    //: 1. read the provided distribution file   
    //: 2. sample the requested NDF  
    //: 3. create a gradient map and retrieve the maximum gradient value  

    /* Reading the input distribution file */
    DistribParameters distribDesc;
    if(!parse_distribution_file(arg_filepath, &distribDesc)) 
    {
        std::cout << "Error : Distribution file is not correct" << std::endl;
        exit(-1);
    }
    /* Creating the requested normal distribution function */
    MicrofacetDistribution* microfacet_ndf_ptr = create_normal_distribution_function(distribDesc);
    if(nullptr == microfacet_ndf_ptr)
    {
        std::cout << "Error : Normal distribution function is undefined" << std::endl;
        exit(-1);
    }

    /* Sampling the requested normal distribution function */
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution< scalar > rng(0.f, 1.f);
    float *directions = new float[nrow*ncol*3];
    
    float max_abs_gradient = 0.f;
    for(int i=0; i < nrow*ncol; i++) 
    {
        scalar u = rng(gen);
        scalar v = rng(gen);

        Vec3f s = microfacet_ndf_ptr->sample(u, v);
        directions[i*3+0] = static_cast<float>( 0.0f );
        directions[i*3+1] = static_cast<float>( -s.x/s.z );
        directions[i*3+2] = static_cast<float>( -s.y/s.z );

        max_abs_gradient = Real::max(
            max_abs_gradient,
            fabsf(directions[i*3+1]),
            fabsf(directions[i*3+2])
        );
    }

    
    float gradient_max    = ceil(max_abs_gradient);
    float gradient_limit  = BBDef::Min(gradient_max,30.f);

    size_t  gradient_grid_size  = 300;
    double grid_step = (gradient_limit*2.0) / double(gradient_grid_size);
    CMatrixd gx(nrow,ncol), gy(nrow,ncol);
    for(size_t p=0; p < size_t(nrow*ncol); p++)
    {
        float vgx=Real::clamp(directions[p*3+1],-gradient_limit,gradient_limit);
        float vgy=Real::clamp(directions[p*3+2],-gradient_limit,gradient_limit);
        gx(p)= double(vgx); 
        gy(p)= double(vgy);
    }

    //: Exporting the initial sampled slopes set
    export_slope_to_pfm(gx,gy,arg_statistics_dir+"normals/normalmap.pfm", nrow);

    delete[] directions;    
    delete microfacet_ndf_ptr;

    //Convert to list of gradients and init. a gradient map
    CArray2D< CPair< size_t, CStack< TGradPos > > > listgradpos(gradient_grid_size,gradient_grid_size);
    for(size_t p=0; p < gradient_grid_size*gradient_grid_size; p++)
        listgradpos(p).m_v2.SetSizeStandard(4096);

    
    //: Now we perform a first gradient integration if no constraint is provided

    double sizesurfx=double(gx.GetSizeCol());
    double sizesurfy=double(gy.GetSizeRow());
    CMatrixd gxn,gyn;
    CMatrixd gxe,gye;
    CTimer t0;
    t0.Start();
   
    if(!constraints_enabled)
    {
        GradInt2D::FrankotChellappa(surface,gx,gy);
    }
    
    //: We then shift the surface using its mean
    double vmean=0.0;
    for(size_t p=0; p < size_t(surface.GetSize()); p++)
        vmean+=surface(p);
    vmean/=double(size_t(surface.GetSize())) ;
    surface-=vmean;

    //: We prepare the low filter 
    CMatrixd filterhf(surface.GetSize());
    size_t midr=filterhf.GetSizeRow()/2;
    size_t midc=filterhf.GetSizeCol()/2;

    for(size_t r=0; r < filterhf.GetSizeRow(); r++)
        for(size_t c=0; c < filterhf.GetSizeCol(); c++)
        {
            double distr=fabs(double(midr)-double(r));
            double distc=fabs(double(midc)-double(c));
            double v=1.0-exp(-(distr*distr+distc*distc)/(2.0*3.0));
            filterhf(r,c)=v;
        }

    //: We prepare the morphological kernel
    MMorpho::CEBin2D elem;
    elem.Square(3,3);


    //: We can now launch the iterative generation process

    int     barwidth=70;
    float   progress=0.f;
    double  fulltime=0.0;
    for(int it=0; it < n_of_iterations; it++)
    {
        t0.Stop();
        fulltime += t0.GetElapsedTime_ms();

        //: Each iteration we performs the following steps : 
        //: * Compute the surface gradient 
        //: * Perform the facets swaps (`ModifyGradient`)
        //: * Perform the gradient integration (`GradInt2D::FrankotChellappa`)
        //: * Finally, shift the surface by its mean 

        ComputeGradient(surface,gxe,gye);

        //: If requested some files are exported to keep track of the process
        if(statistics_enabled)
        {
            std::string surface_name(arg_statistics_dir+"stereo/surface_it_"+std::to_string(int(it))+".bin" );
            bsave = export_height_map_stereophotometrie(surface_name,surface,sizesurfx,sizesurfy);
            // std::string process_name(arg_statistics_dir+"process/surface_it_"+std::to_string(int(it))+".png");
            // export_gradient_to_normal_map_png(gxe,gye,process_name,nrow);
            std::string process_name(arg_statistics_dir+"process/surface_it_"+std::to_string(int(it))+".pfm");
            export_slope_to_pfm(gxe,gye,process_name,nrow);

        }
        t0.Start();

        ModifyGradient(gx,gy,gxe,gye,gxn,gyn,listgradpos,gradient_limit,grid_step,gradient_grid_size);
   
        CSize2D sizesurf=gxn.GetSize();
        CSize2D sizesurfpad = sizesurf/size_t(2);
        gxn.PadArray(sizesurfpad,ARRAY_PADDING_SYMMETRIC);
        gyn.PadArray(sizesurfpad,ARRAY_PADDING_SYMMETRIC);

        GradInt2D::FrankotChellappa(surface,gxn,gyn);

        surface.Resize(sizesurf,ARRAY2D_RESIZE_CENTER);
        double vmean=0.0;
        for(size_t p=0; p < size_t(surface.GetSize()); p++)
            vmean+=surface(p);
        vmean/=double(size_t(surface.GetSize())) ;
        surface-=vmean;

        //: A low-frequency filter is applied in the Spectral domain 
        //: Knowing that a Convolution in the spatial domain becomes a product in the spectral domain 

        if(it < (n_of_iterations -2))
        {
            CFFT2D< double, double > coreFFT;
            CFFT2D< CComplex< double >, double > coreiFFT;
            CMatrix< CComplex< double > > SURFACE;
            SURFACE = coreFFT.FFT(surface);
            SURFACE = coreFFT.Shift(SURFACE);
           
            for(size_t r=0; r < SURFACE.GetSizeRow(); r++)
            for(size_t c=0; c < SURFACE.GetSizeCol(); c++)
            {
                SURFACE(r,c)*=filterhf(r,c);
            }
            
            SURFACE = coreFFT.iShift(SURFACE);
            SURFACE = coreiFFT.iFFT(SURFACE);
            for(size_t p=0; p < surface.GetSize(); p++)
                surface(p)=SURFACE(p);
        }

        //: If requested, we limit the surface height by clamping it and perform an erosion followed by a convolution 
        if(height_map_limit != MAX_REAL_NUMBER && it < (n_of_iterations-50))
        {
            //Supprime les points
            CImageb imlim,imlimm;
            imlim.Zero(surface.GetSize());
            for(size_t i=0; i < surface.GetSize(); i++)
            {
                if(surface(i) > height_map_limit)
                {
                    surface(i)=height_map_limit;
                    imlim(i)=true;
                }
            }
            imlimm=MMorpho::Erosion(imlim,elem);
            imlim-=imlimm;
            CMatrixd kernel(3,3);
            kernel.SetOne();
            kernel/=double(kernel.GetFullSize());

            CMatrixd surfacefiltered=surface.Convolve(kernel,MATRIX_CONV_SAME);
            for(size_t i=0; i < surface.GetSize(); i++)
                if(imlimm(i))
                    surface(i)=surfacefiltered(i);
        }

        //: If it's the last iteration
        if(it==(n_of_iterations-1))
        {
            ComputeGradient(surface,gxe,gye);
            //removing .obj extensions
            size_t dotindex = arg_output.find_last_of(".");
            if(dotindex!=std::string::npos)
            {
                std::string slope_file_name = arg_output.substr(0,dotindex) + "_slopemap.pfm";
                export_slope_to_pfm(gxe,gye,slope_file_name,nrow);
            }
        }

        progress = float(it+1)/float(n_of_iterations);
    }

    t0.Stop();
    fulltime += t0.GetElapsedTime_ms();
    g_log << "Time for surface generation : " << fulltime/1000.0 << " s." << std::endl;

    //: Finally we export the generated surface
    bsave = export_surface_to_obj(surface, arg_output,sizesurfx,sizesurfy);
    printf("# Saved %s : \t%s\n", arg_output.c_str(), (bsave ? "OK" : "FAILED") );

    //: Exporting a simple log
    std::ofstream stream;
    stream.open(arg_statistics_dir+"log.txt", std::ios_base::out);
    if(! stream.is_open()) 
    {
        std::cout << "failed to create log_file" << std::endl; 
    }
    else
    {
        stream << g_log.str();
        stream.close();
    }

    MemoryManager_SaveToFile("Memory.log");
    
    return(0);
}

/**
 * @brief Create a normal distribution function from a descprition structure
 * @return MicrofacetDistribution* 
 */
MicrofacetDistribution* create_normal_distribution_function(const DistribParameters & desc)
{
    MicrofacetDistribution* ndfptr = nullptr;
    switch(desc.info)
    {
        case DISTRIBType::D_BECKMANN:
        {
            ndfptr = new Beckmann(desc.alpha_x,desc.alpha_y);
        } break;

        case DISTRIBType::D_GGX:
        {
            ndfptr = new GGX(desc.alpha_x,desc.alpha_y);
        } break;

        case DISTRIBType::D_STD:
        {
            ndfptr = new StudentT(desc.alpha_x,desc.alpha_y,desc.gamma);
        } break;

        case DISTRIBType::D_USER:
        {
            ndfptr = new PiecewiseLinearNDF(desc.dx, desc.dy);
        } break;

        case DISTRIBType::D_NONE:
        default: break;
    }
    return(ndfptr);
}

/**
 * @brief Compute the surface gradient (using finite difference)
 * 
 * @param surface   (IN: ) Heightmap
 * @param gx        (OUT:) X slope
 * @param gy        (OUT:) Y slope
 */
void ComputeGradient(const CMatrixd &surface, CMatrixd &gx, CMatrixd &gy)
{
    gx.Zero(surface.GetSize());
    gy.Zero(surface.GetSize());

    for(size_t r=1; r < surface.GetSizeRow()-1; r++)
    for(size_t c=1; c < surface.GetSizeCol()-1; c++)
    {
        gx(r,c)=(surface(r,c+1)-surface(r,c-1))/2.0;
        gy(r,c)=(surface(r+1,c)-surface(r-1,c))/2.0;
    }
}


void NextSpiralPoint(int ax, int ay, int &dx, int &dy, int &nx, int &ny)
{
    if( (ax==ay)
     || ((ax==-ay)&&(ax < 0))
     || ((ax==(1-ay))&&( ax > 0)))
     {
        int t=dx;
        dx = -dy;
        dy = t;
     }
    nx = ax+dx;
    ny = ay+dy;
}

/**
 * @brief Swap facets
 * 
 * @param gx            Starting X gradient used to update surface 
 * @param gy            Starting Y gradient used to update surface
 * @param gxe           Current X gradient of the surface
 * @param gye           Current Y gradient of the surface
 * @param gxn           New X gradient  
 * @param gyn           New Y gradient
 * @param listgrad      2D grid use for matching
 * @param gradlim       Limit of the gradient
 * @param stepgrid      Step between each grid cells
 * @param gridsize      Width of the grid
 */
void ModifyGradient(CMatrixd &gx, CMatrixd &gy,     
                    CMatrixd &gxe, CMatrixd &gye,   
                    CMatrixd &gxn, CMatrixd &gyn,   
                    CArray2D< CPair< size_t , CStack< TGradPos > > >& listgrad, 
                    double gradlim, 
                    double stepgrid,
                    size_t gridsize
                    )
{
    double elim=0.02;
    //Reset the list of free position
    size_t slistgrad=listgrad.GetSize();
    for(size_t p=0; p < slistgrad; p++)
    {
        listgrad(p).m_v1=0;
        listgrad(p).m_v2.Empty();
    }
    //Find problematic position
    CSize2D gsize=gx.GetSize();
    gxn.Allocation(gsize);
    gyn.Allocation(gsize);

    //Generate a list of position
    CArray1D< size_t > listp(gsize.GetSize());
    for(size_t p=0; p<listp.GetSize(); p++)
        listp(p)=p;
    //Random generator for add random position to process
    CRandomGenerator< size_t > randp(long(time(NULL)));

    CArray1Dui arrayposg;
    arrayposg.Allocation(size_t(gsize));
    size_t numg=0;
    size_t pmax=size_t(gsize)-1;
    for(size_t p=0; p < size_t(gsize); p++)
    {
        size_t rp=randp.GetUniform(0,pmax);
        size_t pp=listp(rp);

        listp(rp)=listp(pmax);
        listp(pmax)=pp;
        pmax--;

        double vgx=gx(pp);
        double vgy=gy(pp);

        double vgxe=gxe(pp);
        double vgye=gye(pp);

        double error=fabs(vgx-vgxe)+fabs(vgy-vgye);
        if(error > elim) 
        {
            arrayposg(numg)=(unsigned int)pp;
            numg++;

            double vgxec=BBDef::Clamp(vgxe,-gradlim,gradlim);
            double vgyec=BBDef::Clamp(vgye,-gradlim,gradlim);
            //set to the good list
            size_t nrow = BBDef::Clamp(size_t((gradlim-vgyec)/stepgrid),size_t(0),gridsize-1);
            size_t ncol = BBDef::Clamp(size_t((gradlim-vgxec)/stepgrid),size_t(0),gridsize-1);
            listgrad(nrow,ncol).m_v2.Push(TGradPos(CPoint2Dd(vgxe,vgye),pp));
            listgrad(nrow,ncol).m_v1++;
        }
        else
        {
            gxn(pp)=vgx;
            gyn(pp)=vgy;
        }
    }

    g_log << "Modified values : " << double(numg)/double(size_t(gsize))*100.0 << "%" << std::endl;

    CStack<TGradPos> *pList;
    for(size_t p=0; p < numg; p++)
    {
        size_t pp=arrayposg(p);
        double vgx=gx(pp);
        double vgy=gy(pp);
        size_t nrow = BBDef::Clamp(size_t((gradlim-vgy)/stepgrid),size_t(0),gridsize-1);
        size_t ncol = BBDef::Clamp(size_t((gradlim-vgx)/stepgrid),size_t(0),gridsize-1);
        size_t idx=listgrad(nrow,ncol).m_v1;
        if(idx) //list have free position
        {
            pList=&listgrad(nrow,ncol).m_v2;
            listgrad(nrow,ncol).m_v1--;
        }
        else //find the next list with free position
        {
            int x=0, y=0;
            int dx=0, dy=-1;
            for(;;)
            {
                int nx,ny;
                NextSpiralPoint(x,y,dx,dy,nx,ny);
                x=nx;y=ny;
                int nrowny=int(nrow)+ny;
                if(nrowny < 0 || nrowny>=gridsize)
                    continue;
                int ncolnx=int(ncol)+nx;
                if(ncolnx < 0 || ncolnx>=gridsize)
                    continue;
                idx=listgrad(nrowny,ncolnx).m_v1;
                if(idx)
                {
                    pList=&listgrad(nrowny,ncolnx).m_v2;
                    listgrad(nrowny,ncolnx).m_v1--;
                    break;
                }
            }
        }
        //Find the best value in the list
        size_t bidx=0;
        TGradPos *pGradPos=&(*pList)(0);
        double bgx=(*pGradPos).m_v1(0);
        double bgy=(*pGradPos).m_v1(1);
        double berror=fabs(vgx-bgx)+fabs(vgy-bgy);
        for(size_t pb=1; pb < idx; pb++)
        {
            ++pGradPos;
            double lgx=(*pGradPos).m_v1(0);
            double lgy=(*pGradPos).m_v1(1);
            double error=fabs(vgx-lgx)+fabs(vgy-lgy);
            if(error<berror)
            {
                bidx=pb;
                //bgx=lgx; bgy=lgy;
                berror=error;
                if(error<elim)
                    break;
            }
        }
        //Get the position of the best matching
        size_t ppp=(*pList)(bidx).m_v2;
        //Set the value
        gxn(ppp)=vgx;
        gyn(ppp)=vgy;
        //Swap the value for the next turn
        TGradPos tmp=(*pList)(idx-1);
        (*pList)(idx-1)=(*pList)(bidx);
        (*pList)(bidx)=tmp;
    }
    //Save the new list
    gx=gxn;
    gy=gyn;
}
