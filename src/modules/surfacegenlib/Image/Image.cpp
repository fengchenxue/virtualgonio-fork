#include "Image.h"

///////////////////////////////////
//LES FONCTIONS DE NORMALISATION
template <>
void CImage<CColor3d>::Normalize()
{
    //Cherche le max
    double vmax=MIN_REAL_NUMBER;
    double vmin=MAX_REAL_NUMBER;
    size_t size=this->GetSize();
    CColor3d* ppixel = this->m_Value;
    for(size_t p=0; p<size; p++)
    {
        vmax=BBDef::Max(vmax,(*ppixel)[0],(*ppixel)[1],(*ppixel)[2]);
        vmin=BBDef::Min(vmin,(*ppixel)[0],(*ppixel)[1],(*ppixel)[2]);
        ppixel++;
    }
    ppixel = this->m_Value;
    vmax=1.0f/(vmax-vmin);
    for(size_t p=0; p<size; p++)
    {
        (*ppixel)[0]=((*ppixel)[0]-vmin)*vmax;
        (*ppixel)[1]=((*ppixel)[1]-vmin)*vmax;
        (*ppixel)[2]=((*ppixel)[2]-vmin)*vmax;
        ppixel++;
    }
}

template <>
void CImage<CColor3f>::Normalize()
{
    //Cherche le max
    float vmax=float(MIN_REAL_NUMBER);
    float vmin=float(MAX_REAL_NUMBER);
    size_t size=this->GetSize();
    CColor3f* ppixel = this->m_Value;
    for(size_t p=0; p<size; p++)
    {
        vmax=BBDef::Max(vmax,(*ppixel)[0],(*ppixel)[1],(*ppixel)[2]);
        vmin=BBDef::Min(vmin,(*ppixel)[0],(*ppixel)[1],(*ppixel)[2]);
        ppixel++;
    }
    ppixel = this->m_Value;
    vmax=1.0f/(vmax-vmin);
    for(size_t p=0; p<size; p++)
    {
        (*ppixel)[0]=((*ppixel)[0]-vmin)*vmax;
        (*ppixel)[1]=((*ppixel)[1]-vmin)*vmax;
        (*ppixel)[2]=((*ppixel)[2]-vmin)*vmax;
        ppixel++;
    }
}
