#ifndef _FILE_UTILITY_H_
#define _FILE_UTILITY_H_

#include "Math/Matrix.h"
#include "Geometry/VectorND.h"
#include "Geometry/PointND.h"


bool export_gradient_to_normal_map_bmp(const CMatrixd & dx, const CMatrixd & dy, std::string filename, int side);
bool export_gradient_to_normal_map_png(const CMatrixd & dx, const CMatrixd & dy, std::string filename, int side);
bool export_normal_map_to_png(const CMatrix<CVector3Dd>& mnorm, const std::string & filename, int side);

bool export_slope_to_pfm(const CMatrixd & dx, const CMatrixd & dy, std::string filename, int side);

bool export_histogram(CArray1D<CPoint2Df>& AHisto, const std::string & fileout);
bool export_theta_distribution(CArray1D<CPoint3Df>& ADistribution, const std::string & fileout);
bool export_surface_to_obj(const CMatrixd& hmap, const std::string & fileout, float sizex, float sizey);
bool export_height_map_stereophotometrie(const std::string & filename, const CMatrix<double>& hm, float sizex, float sizey);

CMatrixd import_surface_init(const std::string & filename);

#endif/*_FILE_UTILITY_H_*/


#ifdef FILE_UTILITY_IMPLEMENTATION

#include <stdio.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb/stb_image_write.h"
#define PFM_PARSER_IMPLEMENTATION
#include "pfmparser.h"

bool export_slope_to_pfm(const CMatrixd & dx, const CMatrixd & dy, std::string filename, int side)
{
    float* img_normal_map = new float[side*side*3]();
    int i=0;
    for(size_t p=0; p<dx.GetSize(); p++)
    {
        img_normal_map[i+0] = dx(p);
        img_normal_map[i+1] = dy(p);
        img_normal_map[i+2] = 0.f;
        i+=3;
    }
    
    pfmparser_write_rgb_file(filename.c_str(), img_normal_map, side, side);
    delete[] img_normal_map;
    return true;
}

unsigned char* gradient_to_normal_map(const CMatrixd & dx, const CMatrixd & dy, int side)
{
    int i = 0;
    unsigned char* img_normal_map = new unsigned char[side*side*3]();
    for(size_t p=0; p<dx.GetSize(); p++)
    {
        CVector3Dd normal;
        normal(0)=dx(p);
        normal(1)=dy(p);
        normal(2)=1.0;
        normal.Normalize();
        normal+=1.0;
        normal*=0.5;

        img_normal_map[i+0] = BBDef::Max(0,BBDef::Min(255,int(normal(0)*255.0)))&0x000000ff;
        img_normal_map[i+1] = BBDef::Max(0,BBDef::Min(255,int(normal(1)*255.0)))&0x000000ff;
        img_normal_map[i+2] = BBDef::Max(0,BBDef::Min(255,int(normal(2)*255.0)))&0x000000ff;
        i+=3;
    }
    return img_normal_map;
}

unsigned char* cmatrix_to_normal_map(const CMatrix<CVector3Dd>& mnorm, int side)
{
    int i = 0;
    unsigned char* img_normal_map = new unsigned char[side*side*3]();
    for(size_t p=0; p<mnorm.GetSize(); p++)
    {
        CVector3Dd normal=mnorm(p);
        normal+=1.0;
        normal*=0.5;

        img_normal_map[i+0] = BBDef::Max(0,BBDef::Min(255,int(normal(0)*255.0)))&0x000000ff;
        img_normal_map[i+1] = BBDef::Max(0,BBDef::Min(255,int(normal(1)*255.0)))&0x000000ff;
        img_normal_map[i+2] = BBDef::Max(0,BBDef::Min(255,int(normal(2)*255.0)))&0x000000ff;
        i+=3;
    }
    return img_normal_map;
}




bool export_gradient_to_normal_map_bmp(const CMatrixd & dx, const CMatrixd & dy, std::string filename, int side)
{
    unsigned char* img_normal_map = gradient_to_normal_map(dx,dy,side);
    int write_status = stbi_write_bmp(filename.c_str(), side, side, 3, img_normal_map);
    delete[] img_normal_map;

    if(!write_status)
    {
        printf("Error while writing bmp file : %s\n", filename.c_str());
        return false;
    }
    return true;
}

bool export_gradient_to_normal_map_png(const CMatrixd & dx, const CMatrixd & dy, std::string filename, int side)
{
    unsigned char* img_normal_map = gradient_to_normal_map(dx,dy,side);
    int write_status = stbi_write_png(filename.c_str(), side, side, 3, img_normal_map, 0);
    delete[] img_normal_map;

    if(!write_status)
    {
        printf("Error while writing png file : %s\n", filename.c_str());
        return false;
    }
    return true;
}

bool export_normal_map_to_png(const CMatrix<CVector3Dd>& mnorm, const std::string & filename, int side)
{
    unsigned char* img_normal_map = cmatrix_to_normal_map(mnorm,side);
    int write_status = stbi_write_png(filename.c_str(), side, side, 3, img_normal_map, 0);
    delete[] img_normal_map;

    if(!write_status)
    {
        printf("Error while writing png file : %s\n", filename.c_str());
        return false;
    }
    return true;
}

bool export_height_map_stereophotometrie(const std::string & filename, const CMatrix<double>& hm, float sizex, float sizey)
{
    #define STEREOPHOTOMETRIE_FILE_VERSION "STEREOPHOTOMETRIE_FILE_VERSION_1.0\0"
    FILE *stream = fopen(filename.c_str(), "wb" );
    if(stream==NULL)
      return false;

    fwrite(STEREOPHOTOMETRIE_FILE_VERSION,sizeof(char),strlen(STEREOPHOTOMETRIE_FILE_VERSION),stream);
    int sizeL= (int) hm.GetSizeRow();
    int sizeC= (int) hm.GetSizeCol();
    fwrite(&sizeL,sizeof(int),1,stream);
    fwrite(&sizeC,sizeof(int),1,stream);

    float fsizeL=sizex;           
    float fsizeC=sizey;
    fwrite(&fsizeC,sizeof(float),1,stream);
    fwrite(&fsizeL,sizeof(float),1,stream);

    double val;
    for(int l=0; l<sizeL; l++)
       for(int c=0; c<sizeC; c++)
       {
          val = hm(l,c);
          fwrite(&val,sizeof(double),1,stream);
       }
    fclose(stream);

    return true;  
}


bool export_histogram(CArray1D<CPoint2Df>& AHisto, const std::string & fileout)
{
    FILE *stream = fopen(fileout.c_str(), "w" );
    if(stream==NULL)
      return false;

    fprintf(stream,"%d\n",int(AHisto.GetSize()));
    for(size_t p=0; p<size_t(AHisto.GetSize()); p++)
    {
        fprintf(stream,"%f ", AHisto(p)[0]);
        fprintf(stream,"%d\n",int(AHisto(p)[1]));
    }
    fclose(stream);
    return true;
}

bool export_theta_distribution(CArray1D<CPoint3Df>& ADistribution, const std::string & fileout)
{
    FILE *stream = fopen(fileout.c_str(), "w" );
    if(stream==NULL)
      return false;

    fprintf(stream,"%d\n",int(ADistribution.GetSize()));
    for(size_t p=0; p<size_t(ADistribution.GetSize()); p++)
    {
        fprintf(stream,"%f ", ADistribution(p)[0]);
        fprintf(stream,"%f ", ADistribution(p)[1]);
        fprintf(stream,"%f\n",ADistribution(p)[2]);
    }
    fclose(stream);
    return true;
}

bool export_surface_to_obj(const CMatrixd& hmap, const std::string & fileout, float sizex, float sizey)
{
    FILE *stream = fopen(fileout.c_str(), "w" );
    if(stream==NULL)
      return false;

    //Ecriture du nom de l'objet
    fprintf(stream,"g heighmap\n");

    double stepX=sizex/double(hmap.GetSizeCol());
    double stepY=sizey/double(hmap.GetSizeRow());

    //Ecriture de ts les points
    for(size_t x=0; x<hmap.GetSizeCol(); x++)
        for(size_t y=0; y<hmap.GetSizeRow(); y++)
            fprintf(stream,"v %f %f %f\n",double(x)*stepX,double(y)*stepY,hmap(y,x));

    //Ecriture de ts les triangles
    int sx = (int) hmap.GetSizeCol();
    for(int y=1; y<int(hmap.GetSizeRow()); y++)
        for(int x=1; x<int(hmap.GetSizeCol()); x++)
        {
            fprintf(stream,"f %d %d %d\n",x+(y-1)*sx,y*sx+x,x+1+(y-1)*sx);
            fprintf(stream,"f %d %d %d\n",x+1+(y-1)*sx,y*sx+x,x+1+y*sx);
        }

    fclose(stream);
    return true;
}

CMatrixd import_surface_init(const std::string & filename)
{
    stbi_set_flip_vertically_on_load(true);
    int width, height, nrComponents;
    unsigned char* data = stbi_load(filename.c_str(), &width, &height, &nrComponents, 1);
    
    CMatrixd surface(width,height);
    for(int p=0; p<width*height; p++)
    {
        surface(p) = double(data[p]/255.0);
    }

    stbi_image_free(data);      
    return(surface);      
}
#endif /*FILE_UTILITY_IMPLEMENTATION*/

