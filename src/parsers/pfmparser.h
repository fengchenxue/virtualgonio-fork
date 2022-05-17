#ifndef _PFM_PARSER_H_
/** Portable Float Map Parser single file library 
 * 
 * Add #define PFM_PARSER_IMPLEMENTATION  before including this file to access the implementation
 * i.e. :   #include "..." 
 *          #include "..."
 *          #define PFM_PARSER_IMPLEMENTATION
 *          #include "pfmparser.h"
 * /!\ Only needed in *ONE* C or Cpp file
 *  
 * You can redefine some MACROS to provide your own mallox/free/assert functions
 * 
 ** Note :
 * 
 * Only one dynamic allocation is performed (using malloc) in this file when loading a pfm file 
 *  via pfmparser_load_rgb_file(const char* filename, int * output_width, int * output_height);
 * 
 *      #define PFMP_MALLOC(x)  your own malloc function    (default is malloc(x)) 
 *      #define PFMP_ASSERT(x)  your own assert function    (default is assert(x))
 *      #define PFMP_LOG(x)     your own logging function   (default is puts(x))
 * 
 * you can disable logging by defining PMFP_NO_LOG before including this file
 **/ 
#define _PFM_PARSER_H_

#ifdef __cplusplus
extern "C" {
#endif


extern float*   pfmparser_load_rgb_file(const char* filename, int * output_width, int * output_height);
extern void     pfmparser_write_rgb_file(const char* filename, float * imgdata, int img_width, int img_height);

extern float*   pfmparser_load_grayscale_file(const char* filename, int * output_width, int * output_height);
extern void     pfmparser_write_grayscale_file(const char* filename, float * imgdata, int img_width, int img_height);


#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif/*_PFM_PARSER_H_*/



















#ifdef PFM_PARSER_IMPLEMENTATION
/** Portable float map file format description
 * (from http://netpbm.sourceforge.net/doc/pfm.html)
 *==============================
 *== PFM Header
 *==============================
 * The PFM header is 3 consecutive "lines" of ASCII text. 
 * After each line is a white space character. 
 * That character is typically a newline character, hence the term "line," but doesn't have to be.
 *---------------
 * 1.   The identifier line contains the characters "PF" or "Pf". 
 *      PF means it's a color PFM. Pf means it's a grayscale PFM.
 * 
 * 2.   The dimensions line contains two positive decimal integers, separated by a blank. 
 *      The first is the width of the image; the second is the height. 
 *      Both are in pixels.
 * 
 * 3.   The Scale Factor / Endianness line is a queer line that jams endianness information into an otherwise sane description of a scale. 
 *      The line consists of a nonzero decimal number, not necessarily an integer.
 *      If the number is negative, that means the PFM raster is little endian. 
 *      Otherwise, it is big endian. 
 *      The absolute value of the number is the scale factor for the image.
 *      The scale factor tells the units of the samples in the raster. 
 *      You use somehow it along with some separately understood unit information to turn a sample value into something meaningful, such as watts per square meter.
 *
 *==============================
 *== PFM Raster
 *==============================
 * The raster is a sequence of pixels, packed one after another, with no delimiters of any kind. They are grouped by row, with the pixels in each row ordered left to right and the rows ordered bottom to top.
 * Each pixel consists of 1 or 3 samples, packed one after another, with no delimiters of any kind. 
 * 1 sample for a grayscale PFM and 3 for a color PFM (see the Identifier Line of the PFM header).
 * Each sample consists of 4 consecutive bytes. 
 * The bytes represent a 32 bit string, in either big endian or little endian format, as determined by the Scale Factor / Endianness line of the PFM header. 
 * That string is an IEEE 32 bit floating point number code. 
 * Since that's the same format that most CPUs and compiler use, you can usually just make a program use the bytes directly as a floating point number, after taking care of the endianness variation.
 **/

#if defined(_MSC_VER) && (_MSC_VER >= 1400)
    #define USE_CRT_SECURE_FUNCTION
#endif

#ifndef PFMP_MALLOC
    #include <stdlib.h>
    #define PFMP_MALLOC(x) malloc(x)
#endif/*PFMP_MALLOC*/

#ifndef PFMP_ASSERT
    #include <assert.h>
    #define PFMP_ASSERT(x) assert(x)
#endif/*PFMP_ASSERT*/

#if !defined(PFMP_LOG) && !defined(PFMP_NO_LOG)
    #define PFMP_LOG(x) { PFMP_ASSERT(x); puts(x); }
#else 
    #define PFMP_NO_LOG(x)
#endif/*PFMP_LOG*/

#include <stdio.h>  //: File;
#include <errno.h>  //: errno_t;
#include <string.h> //: strerrorlen_s, strerror_s, strcmp;
#include <stdint.h> //: uint32_t;

//=============================================================================================
//== PFM PARSER PRIVATE API ===================================================================
//=============================================================================================

typedef enum _pfmp_endian_type
{
    PFMP_ENDIAN_LITTLE   ,
    PFMP_ENDIAN_BIG      ,
    PFMP_ENDIAN_ERROR
} _pfmp_endian_type;

typedef union _pfmp_var_endian_f
{
    float value;
    unsigned char bytes[sizeof(float)];
} _pfmp_var_endian_f;

static _pfmp_endian_type _pfmparser__platform_endianness()
{
    uint32_t endianness_test_variable = 0xdeadbeef;
    unsigned char* byte = (unsigned char*) &endianness_test_variable;
    if( ((*byte) ^ 0xef)==0 )
        return(PFMP_ENDIAN_LITTLE);
    else if( ((*byte) ^ 0xde)==0 )
        return(PFMP_ENDIAN_BIG);
    else
        return(PFMP_ENDIAN_ERROR);
}

static int _pfmparser__is_endian_swap_needed(float requested_pfm_endianness)
{
    PFMP_ASSERT( requested_pfm_endianness!=0.f );
    _pfmp_endian_type platform_endianness = _pfmparser__platform_endianness();
    PFMP_ASSERT( (PFMP_ENDIAN_ERROR != platform_endianness) && "Platform endianness undefined" );
    // PFM file format states that negative value is little endian and positive is big endian
    return(
        ((PFMP_ENDIAN_BIG      == platform_endianness) && (requested_pfm_endianness < 0.f)) || 
        ((PFMP_ENDIAN_LITTLE   == platform_endianness) && (requested_pfm_endianness > 0.f)) 
    );
}

static void _pfmparser__endian_swap_f(float * value)
{
    _pfmp_var_endian_f source;
    _pfmp_var_endian_f destination;
    
    source.value = (*value);
    size_t size_of_float = sizeof(float);
    for(size_t k=0 ;  k < size_of_float ; k++)
    {
        destination.bytes[k] = source.bytes[size_of_float - 1 - k];
    }

    (*value) = destination.value;
}

static FILE* _pfmparser__open_file(const char* filename, const char* mode)
{
    FILE* file_ptr = NULL;

    #if defined(USE_CRT_SECURE_FUNCTION)
        errno_t file_err_status;
        if( (file_err_status = fopen_s( &file_ptr, filename, mode)) != 0 )
        {
            PFMP_LOG(strerror(errno));
            // char errbuf[100] , msgbuff[256];
            // strerror_s(errbuf, sizeof(errbuf), file_err_status);
            // fprintf_s(stderr, "Error while opening file '%s': %s\n", filename, errbuf);
            file_ptr = NULL;
        }
    #else
        file_ptr = fopen(filename, mode);
        if(!file_ptr)
        {
            PFMP_LOG(strerror(errno));
        }
    #endif

    return(file_ptr); 
}


//=============================================================================================
//== PFM PARSER PUBLIC API ====================================================================
//=============================================================================================

extern float* pfmparser_load_rgb_file(const char* filename, int * output_width, int * output_height)
{
    *output_width = *output_height = -1;

    FILE * file_ptr = _pfmparser__open_file(filename, "rb");
    if(file_ptr)
    {
        //-- PFM Header -------------------------------------------------------
        // 1. The identifier line : PF for color PFM , Pf for grayscale PFM.
        char  pfm_identifier[2];
        // 2. The dimensions line : 1st is the width , 2nd is the height.
        int   pfm_width, pfm_height;
        // 3. The Scale factor / Endiannes line : negative is little endian, positive is big endian, abs(endiannes) is the scale (number of samples in the raster)
        float pfm_scale_endian;

   #if defined(USE_CRT_SECURE_FUNCTION)
        fscanf_s(file_ptr, "%c"     , &pfm_identifier[0], 1);
        fscanf_s(file_ptr, "%c"     , &pfm_identifier[1], 1);
        fscanf_s(file_ptr, " %i %i ", &pfm_width, &pfm_height);
        fscanf_s(file_ptr, " %f "   , &pfm_scale_endian);
    #else
        fscanf(file_ptr, "%c"     , &pfm_identifier[0]);
        fscanf(file_ptr, "%c"     , &pfm_identifier[1]);
        fscanf(file_ptr, " %i %i ", &pfm_width, &pfm_height);
        fscanf(file_ptr, " %f "   , &pfm_scale_endian);
    #endif


        if(strcmp(pfm_identifier, "Pf") == 0)
        {
            PFMP_LOG("pfmparser_load_rgb_file : PFM file is a grayscale image, please use pfmparser_load_grayscale_file(...).\n");
            fclose(file_ptr);
            return(NULL);
        }
        
        //-- PFM Raster -------------------------------------------------------
        int     img_data_count  = pfm_width * pfm_height * 3;
        size_t  img_data_size   = img_data_count * sizeof(float);
        float   *pixel_data_ptr = (float*) PFMP_MALLOC( img_data_size );

        if(!pixel_data_ptr)
        {
            PFMP_LOG("pfmparser_load_rgb_file : Failed to allocate image buffer. Returned NULL.\n");
            fclose(file_ptr);
            return(NULL);
        }

        // fread_s( pixel_data_ptr, img_data_size, sizeof(float), img_data_count, file_ptr );
        fread(pixel_data_ptr, sizeof(float), img_data_count, file_ptr);
        fclose(file_ptr);

        if(_pfmparser__is_endian_swap_needed(pfm_scale_endian))
        {
            printf("Endian swap !\n");
            for(int i=0; i<img_data_count; i++)
                _pfmparser__endian_swap_f( &pixel_data_ptr[i] );
        }

        *output_width = pfm_width;
        *output_height = pfm_height;
        return(pixel_data_ptr);
    }
    return(NULL);
}

extern void pfmparser_write_rgb_file(const char* filename, float * imgdata, int img_width, int img_height)
{
    FILE * file_ptr = _pfmparser__open_file(filename, "wb");
    if(file_ptr)
    {
        _pfmp_endian_type endianness = _pfmparser__platform_endianness();
        PFMP_ASSERT( PFMP_ENDIAN_ERROR != endianness );
        float img_endianness = (PFMP_ENDIAN_LITTLE==endianness) ? -1.f : +1.f;

        int img_data_size = img_width * img_height * 3;

        //-- PFM Header -------------------------------------------------------
        // 1. The identifier line : PF for color PFM , Pf for grayscale PFM.
        // 2. The dimensions line : 1st is the width , 2nd is the height.
        // 3. The Scale factor / Endiannes line : negative is little endian, positive is big endian, abs(endiannes) is the scale (number of samples in the raster)
        fprintf(file_ptr, "PF %i %i %f\n", img_width, img_height, img_endianness);
        //-- PFM Raster -------------------------------------------------------
        fwrite(imgdata, sizeof(float), img_data_size, file_ptr);
        fclose(file_ptr);
    }
}

extern float* pfmparser_load_grayscale_file(const char* filename, int * output_width, int * output_height)
{
    *output_width = *output_height = -1;
    
    FILE * file_ptr = _pfmparser__open_file(filename, "rb");
    if(file_ptr)
    {
        //-- PFM Header -------------------------------------------------------
        // 1. The identifier line : PF for color PFM , Pf for grayscale PFM.
        char  pfm_identifier[2];
        // 2. The dimensions line : 1st is the width , 2nd is the height.
        int   pfm_width, pfm_height;
        // 3. The Scale factor / Endiannes line : negative is little endian, positive is big endian, abs(endiannes) is the scale (number of samples in the raster)
        float pfm_scale_endian;

    #if defined(USE_CRT_SECURE_FUNCTION)
        fscanf_s(file_ptr, "%c"     , &pfm_identifier[0], 1);
        fscanf_s(file_ptr, "%c"     , &pfm_identifier[1], 1);
        fscanf_s(file_ptr, " %i %i ", &pfm_width, &pfm_height);
        fscanf_s(file_ptr, " %f "   , &pfm_scale_endian);
    #else
        fscanf(file_ptr, "%c"     , &pfm_identifier[0]);
        fscanf(file_ptr, "%c"     , &pfm_identifier[1]);
        fscanf(file_ptr, " %i %i ", &pfm_width, &pfm_height);
        fscanf(file_ptr, " %f "   , &pfm_scale_endian);
    #endif

        if(strcmp(pfm_identifier, "PF") == 0)
        {
            PFMP_LOG("pfmparser_load_grayscale_file : PFM file is a rgb image, please use pfmparser_load_rgb_file(...). Returned NULL.\n");
            // fprintf_s(stderr, "pfmparser_load_grayscale_file : PFM file is a rgb image, please use pfmparser_load_rgb_file(...). Returned NULL.\n");
            fclose(file_ptr);
            return(NULL);
        }
        
        //-- PFM Raster -------------------------------------------------------
        int     img_data_count  = pfm_width * pfm_height;
        size_t  img_data_size   = img_data_count * sizeof(float);
        float   *pixel_data_ptr = (float*) PFMP_MALLOC( img_data_size );
        
        if(!pixel_data_ptr)
        {
            PFMP_LOG("pfmparser_load_rgb_file : Failed to allocate image buffer. Returned NULL.\n");
            // fprintf_s(stderr, "pfmparser_load_rgb_file : Failed to allocate image buffer. Returned NULL.\n");
            fclose(file_ptr);
            return(NULL);
        }

        // fread_s( pixel_data_ptr, img_data_size, sizeof(float), img_data_count, file_ptr );
        fread(pixel_data_ptr, sizeof(float), img_data_count, file_ptr);
        fclose(file_ptr);

        if(_pfmparser__is_endian_swap_needed(pfm_scale_endian))
        {
            printf("Endian swap !\n");
            for(int i=0; i<img_data_count; i++)
                _pfmparser__endian_swap_f( &pixel_data_ptr[i] );
        }

        *output_width = pfm_width;
        *output_height = pfm_height;
        return(pixel_data_ptr);
    }
    return(NULL);
}

extern void pfmparser_write_grayscale_file(const char* filename, float * imgdata, int img_width, int img_height)
{
    FILE * file_ptr = _pfmparser__open_file(filename, "wb");
    if(file_ptr)
    {
        _pfmp_endian_type endianness = _pfmparser__platform_endianness();
        PFMP_ASSERT( PFMP_ENDIAN_ERROR != endianness );
        float   img_endianness  = (PFMP_ENDIAN_LITTLE==endianness) ? -1.f : +1.f;
        int     img_data_size   = img_width * img_height;

        fprintf(file_ptr, "Pf %i %i %f\n", img_width, img_height, img_endianness);
        fwrite(imgdata, sizeof(float), img_data_size, file_ptr);
        fclose(file_ptr);
    }
}

#endif/* PFM_PARSER_IMPLEMENTATION */

