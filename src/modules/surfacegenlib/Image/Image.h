#if !defined(CIMAGE_H)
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
#define CIMAGE_H

#pragma once

#include "../Math/Matrix.h"
#include "../Geometry/PointND.h"
#include "../Material/ColorN.h"

//!\brief Un classe pour gerer des images.
template <typename T>
class CImage : public CMatrix<T>
{
//Variables internes
protected:

//Les fonctions internes
protected:
    inline void PlotLine(size_t x0, size_t y0, size_t x1, size_t y1, const T& color)
    {
        int ix0=int(x0),iy0=int(y0);
        int ix1=int(x1),iy1=int(y1);
        int dx = abs(ix1-ix0) , sx= (x0<x1) ? 1 : -1;
        int dy = -abs(iy1-iy0), sy= (y0<y1) ? 1 : -1;
        int syp=sy*this->m_Size[1];
        int err=dx+dy, e2=0;
        T* ppixel=this->m_Value+y0*this->m_Size[1]+x0;
        for(;;)
        {
            (*ppixel)=color;
            if(x0==x1 && y0==y1)
                break;
            e2=(err<<1);
            if(e2>=dy)
            {
                err+=dy;
                x0+=sx;
                ppixel+=sx;
            }
            if(e2<=dx)
            {
                err+=dx;
                y0+=sy;
                ppixel+=syp;
            }
        }
    };

    inline void PlotLineWidth(size_t x0, size_t y0, size_t x1, size_t y1, const T& color, float wd)
    {
        int ix0=int(x0),iy0=int(y0);
        int ix1=int(x1),iy1=int(y1);
        int dx = abs(ix1-ix0) , sx= (x0<x1) ? 1 : -1;
        int dy = abs(iy1-iy0), sy= (y0<y1) ? 1 : -1;
        size_t syp=sy*this->m_Size[1];
        int err = dx-dy, e2;
        size_t x2, y2;
        float ed = ((dx+dy)==0) ? 1.0f : sqrt(float(dx*dx)+float(dy*dy));
        T* ppixel=this->m_Value+y0*this->m_Size[1]+x0;
        wd=(wd+1.0f)/2.0f;
        for(;;)
        {
            (*ppixel)=color;
            e2=err;
            x2=x0;
            if(2*e2 >= -dx)
            {
                T* ptmp=ppixel;
                for(e2+=dy, y2=y0; (e2<ed*wd) && (y1!=y2 || dx>dy); e2+=dx)
                {
                    BB_ASSERT(y2<this->m_Size[0] && y2>0);
                    (*ptmp) = color;
                    y2+=sy;
                    ptmp+=syp;
                }
                if(x0==x1)
                    break;
                e2=err;
                err-=dy;
                x0+=sx;
                ppixel+=sx;
            }
            if(2*e2 <= dy)
            {
                T* ptmp=ppixel;
                for(e2=dx-e2; (e2<ed*wd) && (x1!=x2 || dx<dy); e2+=dy)
                {
                    BB_ASSERT(x2<this->m_Size[1] && x2>0);
                    (*ptmp)=color;
                    x2+=sx;
                    ptmp+=sx;
                }
                if(y0==y1)
                    break;
                err+=dx;
                y0+=sy;
                ppixel+=syp;
            }
        }
    };

    inline void PlotCircle(size_t xc, size_t yc, int radius, const T& color)
    {
        int x=-radius, y=0, err= 2-(radius<<1);
        T* pp0=this->m_Value+yc*this->m_Size[1]+xc-x;
        T* pp1=this->m_Value+(yc-x)*this->m_Size[1]+xc;
        T* pp2=this->m_Value+yc*this->m_Size[1]+xc+x;
        T* pp3=this->m_Value+(yc+x)*this->m_Size[1]+xc;
        do
        {
            (*pp3)=(*pp2)=(*pp1)=(*pp0)=color;
            radius=err;
            if(radius<=y)
            {
                err+= ((++y)<<1)+1;
                pp0+=this->m_Size[1];
                pp2-=this->m_Size[1];
                pp1--;
                pp3++;
            }
            if(radius>x || err>y)
            {
                err+= ((++x)<<1)+1;
                pp0--;
                pp2++;
                pp1-=this->m_Size[1];
                pp3+=this->m_Size[1];
            }
        }
        while(x<0);
    };

    inline void PlotCircleWidth(size_t xc, size_t yc, int radius, const T& color, float wd)
    {
        int wd2=(size_t(wd)>>1);
        int r0=radius+wd2, r1=radius-wd2;
        int r0r0=r0*r0 , r1r1=r1*r1;
        int yy,xx;
        T* pp=this->m_Value+(yc-r0)*this->m_Size[1]+xc-r0;
        size_t sr=this->m_Size[1]-(r0<<1)-1;
        for(int y=-r0; y<=r0; y++)
        {
            yy=y*y;
            for(int x=-r0; x<=r0; x++)
            {
                xx=x*x+yy;
                if(xx<=r0r0 && xx>=r1r1)
                    (*pp)=color;
                pp++;
            }
            pp+=sr;
        }
    };

    inline void PlotCircleFill(size_t xc, size_t yc, int radius, const T& color)
    {
        PlotLine(xc,yc-radius, xc,yc+radius, color);
        int f = 1-radius;
        int ddf_x = 1;
        int ddf_y = -2 * radius;
        int x = 0;
        int y = radius;
        while(x<y)
        {
            if(f >= 0)
            {
                y--;
                ddf_y += 2;
                f += ddf_y;
            }
            x++;
            ddf_x += 2;
            f += ddf_x;

            PlotLine(xc+x,yc-y, xc+x,yc+y, color);
            PlotLine(xc+y,yc-x, xc+y,yc+x, color);

            PlotLine(xc-x,yc-y, xc-x,yc+y, color);
            PlotLine(xc-y,yc-x, xc-y,yc+x, color);
        }
    };

//Les fonctions publiques
public:
    //!Constructeur simple.
    CImage() : CMatrix<T>() {};

    //!Constructeur avec initialisation.
    /*!
        \param sizeRow Le nombre de lignes.
        \param sizeCol Le nombre de colonnes.
    */
    CImage(size_t sizeRow, size_t sizeCol) : CMatrix<T>(CSize2D(sizeRow,sizeCol)) {};

    //!Constructeur avec initialisation.
    /*!
        \param size La taille du conteneur.
    */
    CImage(const CSizeND<2>& size) : CMatrix<T>(size) {};

    //!Le constructeur avec initialisation.
    /*!
        \param source Un conteneur a recopier dans la classe.
    */
    CImage(const CArrayND<T,2>& source) : CMatrix<T>(source) {};

    //!Destructeur
    virtual ~CImage()
    {
    };

    //!Fonction pour modifier la taille d'image suivant l'algorithme du plus proche voisin.
    /*!
        \param size La nouvelle taille de l'image.
    */
    CImage<T> ResizeNearest(const CSizeND<2>& size)
    {
        //Creation d'une nouvelle image
        CImage<T> newim;
        if(size.GetSize()==0)
            return newim;
        newim.Allocation(size);
        //Copie les pixels en fonction du plus proche voisin
        size_t pr,pc;
        T* ppixel;
        T* pnewpixel=newim.m_Value;
        size_t sizec=this->GetSizeCol();
        size_t sizer=this->GetSizeRow();
        size_t sizecn=newim.GetSizeCol();
        size_t sizern=newim.GetSizeRow();
        float invscaler=float(sizer)/float(size[0]);
        float invscalec=float(sizec)/float(size[1]);
        for(size_t r=0; r<sizern; r++)
        {
            pr=size_t(float(r)*invscaler);
            BB_ASSERT(pr<sizer);
            ppixel=this->m_Value+pr*sizec;
            for(size_t c=0; c<sizecn; c++)
            {
                pc=size_t(float(c)*invscalec);
                BB_ASSERT(pc<sizec);
                (*pnewpixel)=(*(ppixel+pc));
                pnewpixel++;
            }
        }
        return newim;
    };

    //!Fonction pour modifier la taille d'une image suivant l'algorithme du plus proche voisin.
    /*!
        \param scale Le coefficient de modification de la taille.
    */
    CImage<T> ResizeNearest(float scale)
    {
        //Calcule la nouvelle taille.
        CSize2D newsize(this->GetSize());
        newsize[0]=newsize[0]*scale;newsize[1]=newsize[1]*scale;
        return this->ResizeNearest(newsize);
    };

    //!Fonction pour modifier la taille d'une image suivant l'algorithme du filtrage bilinaire.
    /*!
        \param size La nouvelle taille de l'image.
    */
    CImage<T> ResizeBilinear(const CSizeND<2>& size)
    {
        //Creation d'une nouvelle image
        CImage<T> newim;
        if(size.GetSize()==0)
            return newim;
        newim.Allocation(size);
        //Copie les pixels en fonction des voisin
        T pixA,pixB,pixC,pixD;
        size_t pr,pc=0;
        float rdif,cdif;
        T* ppixel;
        T* pnewpixel=newim.m_Value;
        size_t sizec=this->GetSizeCol();
        size_t sizer=this->GetSizeRow();
        size_t sizecn=newim.GetSizeCol();
        size_t sizern=newim.GetSizeRow();
        float rratio=(float(sizer-1))/float(sizern);
        float cratio=(float(sizec-1))/float(sizecn);
        size_t w=sizec;
        for(size_t r=0; r<sizern; r++)
        {
            rdif=rratio*float(r);
            pr=size_t(rdif);
            BB_ASSERT(pr<sizer-1);
            rdif-=float(pr);
            ppixel=this->m_Value+pr*w;
            for(size_t c=0; c<sizecn; c++)
            {
                cdif=cratio*float(c);
                pc=size_t(cdif);
                BB_ASSERT(pc<sizec-1);
                cdif-=float(pc);
                pixA=(*(ppixel+pc));
                pixB=(*(ppixel+pc+1));
                pixC=(*(ppixel+pc+w));
                pixD=(*(ppixel+pc+w+1));
                (*pnewpixel)= pixA*(1.0f-rdif)*(1.0f-cdif)
                              +pixB*cdif*(1.0f-rdif)
                              +pixC*(1.0f-cdif)*rdif
                              +pixD*rdif*cdif;
                pnewpixel++;
            }
        }
        return newim;
    };

    //!Fonction pour modifier la taille d'une image suivant l'algorithme du filtrage bilinaire.
    /*!
        \param scale Le coefficient de modification de la taille.
    */
    CImage<T> ResizeBilinear(float scale)
    {
        //Calcule la nouvelle taille.
        CSize2D newsize(this->GetSize());
        newsize[0]=newsize[0]*scale;newsize[1]=newsize[1]*scale;
        return this->ResizeBilinear(newsize);
    };

    //!Operateur de seuillage
    template <typename U>
    CImage<bool> operator<(const U& th)
    {
        CImage<bool> imth(this->GetSize());
        size_t sizearray=size_t(this->GetSize());
        for(size_t p=0; p<sizearray; p++)
        {
            if((*this)(p)<th)
                imth(p)=true;
            else
                imth(p)=false;
        }
        return imth;
    };

    //!Operateur de seuillage
    template <typename U>
    CImage<bool> operator<=(const U& th)
    {
        CImage<bool> imth(this->GetSize());
        size_t sizearray=size_t(this->GetSize());
        for(size_t p=0; p<sizearray; p++)
        {
            if((*this)(p)<=th)
                imth(p)=true;
            else
                imth(p)=false;
        }
        return imth;
    };

    //!Operateur de seuillage
    template <typename U>
    CImage<bool> operator>(const U& th)
    {
        CImage<bool> imth(this->GetSize());
        size_t sizearray=size_t(this->GetSize());
        for(size_t p=0; p<sizearray; p++)
        {
            if((*this)(p)>th)
                imth(p)=true;
            else
                imth(p)=false;
        }
        return imth;
    };

    //!Operateur de seuillage
    template <typename U>
    CImage<bool> operator>=(const U& th)
    {
        CImage<bool> imth(this->GetSize());
        size_t sizearray=size_t(this->GetSize());
        for(size_t p=0; p<sizearray; p++)
        {
            if((*this)(p)>=th)
                imth(p)=true;
            else
                imth(p)=false;
        }
        return imth;
    };

    //!Fonction pour filtrer l'image.
    /*!
        \param Kernel Le filtre.
        \param padding Le type de padding:
                - ARRAY_PADDING_VALUE : effectue un zero padding sur l'image.
                - ARRAY_PADDING_SYMMETRIC : reproduit les bords de l'image par symetrie.
                - ARRAY_PADDING_REPLICATE : reproduit les bords de l'image.
        \param mode Le mode :
                - MATRIX_CONV_FULL : renvoie une image de taille superieure (+ taille du filtre).
                - MATRIX_CONV_SAME : renvoie une image de la meme taille.
    */
    template <typename U>
    CImage<T> Filter(const CMatrix<U>& Kernel, int padding=ARRAY_PADDING_VALUE,  int mode=MATRIX_CONV_SAME)  const
    {
        //Verification des parametres.
        BB_ASSERT(padding<=ARRAY_PADDING_SYMMETRIC&&mode<MATRIX_CONV_VALID);
        //Creation d'une image temporaire
        CImage<T> imtmp(*this);
        //Effectue le padding
        CSize2D padsize(Kernel.GetSize());
        padsize/=2;
        imtmp.PadArray(padsize,padding);
        //Test sur la taille en fonction du filtre (filtre de taille pair)
        CSize2D imsize=imtmp.GetSize();
        if(Kernel.GetSizeRow()%2==0)
            --imsize[0];
        if(Kernel.GetSizeCol()%2==0)
            --imsize[1];
        if(imtmp.GetSize()!=imsize)
            imtmp.Resize(imsize,ARRAY2D_RESIZE_UP_LEFT);
        //Applique le filtre par une convolution.
        if(mode==MATRIX_CONV_FULL)
            return imtmp.Convolve(Kernel,MATRIX_CONV_SAME);
        else
            return imtmp.Convolve(Kernel,MATRIX_CONV_VALID);
    };

    //!Fonction pour normaliser une image.
    void Normalize(){
            //Cherche le max et min
            T vmax=T(MIN_REAL_NUMBER);
            T vmin=T(MAX_REAL_NUMBER);
            size_t size=this->GetSize();
            T* ppixel = this->m_Value;
            for(size_t p=0; p<size; p++)
            {
                vmax=BBDef::Max(vmax,(*ppixel));
                vmin=BBDef::Min(vmin,(*ppixel++));
            }
            ppixel = this->m_Value;
            vmax=1.0f/(vmax-vmin);
            for(size_t p=0; p<size; p++)
            {
                (*ppixel) = ((*ppixel)-vmin)*vmax;
                ppixel++;
            }
        };

    //!Fonction pour calculer le negatif d'une image
    void Negative(){
            size_t size=this->GetSize();
            T* ppixel = this->m_Value;
            for(size_t p=0; p<size; p++)
            {
                (*ppixel) = T(1)-(*ppixel);
                ppixel++;
            }
        };

///////////////////////////////////
//LES FONCTIONS DE DESSIN

    //!Fonction pour dessiner une ligne dans l'image
    /*!
        \brief Les deux points doivent �tre dans la taille de l'image. Les coordonnees des points sont donnees suivant X et Y qui sont l'inverse entre ligne et colonne.
        \param p1 Le 1er point de la ligne.
        \param p2 Le 2eme point de la ligne.
        \param color La couleur de la ligne.
    */
    inline void DrawLine(const CPoint2Dst& p1, const CPoint2Dst& p2, const T& color)
    {
        BB_ASSERT(p1[1]<this->m_Size[0] && p1[0]<this->m_Size[1]);
        BB_ASSERT(p2[1]<this->m_Size[0] && p2[0]<this->m_Size[1]);
        PlotLine(p1[0],p1[1],p2[0],p2[1],color);
    };

    //!Fonction pour dessiner une ligne dans l'image avec une largeur superieure a 1.
    /*!
        \brief Les deux points doivent �tre dans la taille de l'image. Les coordonnees des points sont donnees suivant X et Y qui sont l'inverse entre ligne et colonne.
        \param p1 Le 1er point de la ligne.
        \param p2 Le 2eme point de la ligne.
        \param color La couleur de la ligne.
        \param wd La taille de la ligne.
    */
    inline void DrawLineWidth(const CPoint2Dst& p1, const CPoint2Dst& p2, const T& color, float wd=2.0f)
    {
        BB_ASSERT(p1[1]<this->m_Size[0] && p1[0]<this->m_Size[1]);
        BB_ASSERT(p2[1]<this->m_Size[0] && p2[0]<this->m_Size[1]);
        BB_ASSERT(wd>=2.0f);
        PlotLineWidth(p1[0],p1[1],p2[0],p2[1],color,wd);
    };

    //!Fonction pour dessiner un rectangle dans l'image.
    /*!
        \brief Les deux points doivent �tre dans la taille de l'image. Les coordonnees des points sont donnees suivant X et Y qui sont l'inverse entre ligne et colonne.
        \param pul Le point en haut a gauche.
        \param pdr Le point en bas a droite.
        \param color La couleur du rectangle.
    */
    inline void DrawRectangle(const CPoint2Dst& pul, const CPoint2Dst& pdr, const T& color)
    {
        BB_ASSERT(pul[1]<this->m_Size[0] && pul[0]<this->m_Size[1]);
        BB_ASSERT(pdr[1]<this->m_Size[0] && pdr[0]<this->m_Size[1]);
        PlotLine(pul[0],pul[1],pdr[0],pul[1],color);
        PlotLine(pdr[0],pul[1],pdr[0],pdr[1],color);
        PlotLine(pdr[0],pdr[1],pul[0],pdr[1],color);
        PlotLine(pul[0],pdr[1],pul[0],pul[1],color);
    };

    //!Fonction pour dessiner un rectangle dans l'image avec une largeur de trait est superieure a 1.
    /*!
        \brief Les deux points doivent �tre dans la taille de l'image. Les coordonnees des points sont donnees suivant X et Y qui sont l'inverse entre ligne et colonne.
        \param pul Le point en haut a gauche.
        \param pdr Le point en bas a droite.
        \param color La couleur du rectangle.
        \param wd La largeur du trait.
    */
    inline void DrawRectangleWidth(const CPoint2Dst& pul, const CPoint2Dst& pdr, const T& color, float wd=2.0f)
    {
        BB_ASSERT(pul[1]<this->m_Size[0] && pul[0]<this->m_Size[1]);
        BB_ASSERT(pdr[1]<this->m_Size[0] && pdr[0]<this->m_Size[1]);
        BB_ASSERT(wd>=2.0f);
        PlotLineWidth(pul[0]-(size_t(wd)>>1)+1,pul[1],pdr[0],pul[1],color,wd);
        PlotLineWidth(pdr[0],pul[1],pdr[0],pdr[1],color,wd);
        PlotLineWidth(pdr[0],pdr[1],pul[0]-(size_t(wd)>>1)+1,pdr[1],color,wd);
        PlotLineWidth(pul[0],pdr[1],pul[0],pul[1],color,wd);
    };

    //!Fonction pour dessiner un cercle dans l'image
    /*!
        \brief Le cercle doit etre dans l'image.
        \param pc Le centre du cercle.
        \param radius Le rayon du cercle.
        \param color La couleur du cercle.
    */
    inline void DrawCircle(const CPoint2Dst& pc, size_t radius, const T& color)
    {
        BB_ASSERT((pc[1]+radius)<this->m_Size[0] && (pc[0]+radius)<this->m_Size[1]);
        BB_ASSERT(pc[1]>=radius && pc[0]>=radius);
        PlotCircle(pc[0],pc[1],radius,color);
    };

    //!Fonction pour dessiner un cercle plein dans l'image
     /*!
        \brief Le cercle doit etre dans l'image.
        \param pc Le centre du cercle.
        \param radius Le rayon du cercle.
        \param color La couleur de remplissage du cercle.
    */
    inline void DrawFilledCircle(const CPoint2Dst& pc, size_t radius, const T& color)
    {
        BB_ASSERT((pc[1]+radius)<this->m_Size[0] && (pc[0]+radius)<this->m_Size[1]);
        BB_ASSERT(pc[1]>=radius && pc[0]>=radius);
        PlotCircleFill(pc[0],pc[1],radius,color);
    };

    //!Fonction pour dessiner un cercle dans l'image
    /*!
        \brief Le cercle doit etre dans l'image.
        \param pc Le centre du cercle.
        \param radius Le rayon du cercle.
        \param color La couleur du cercle.
        \param wd La largeur du trait.
    */
    inline void DrawCircleWidth(const CPoint2Dst& pc, size_t radius, const T& color, float wd=2.0f)
    {
        BB_ASSERT((pc[1]+radius+(size_t(wd)>>1))<this->m_Size[0] && (pc[0]+radius+(size_t(wd)>>1))<this->m_Size[1]);
        BB_ASSERT(pc[1]>=(radius+(size_t(wd)>>1)) && pc[0]>=(radius+(size_t(wd)>>1)));
        BB_ASSERT(wd>=2.0f);
        PlotCircleWidth(pc[0],pc[1],radius,color,wd);
    };
};


///////////////////////////////////
//LES FONCTIONS DE NORMALISATION
template <>
void CImage<CColor3d>::Normalize();

template <>
void CImage<CColor3f >::Normalize();

///Les definitions
typedef CImage<float>                   CImagef;
typedef CImage<double>                  CImaged;
typedef CImage<char>                    CImagec;
typedef CImage<unsigned char>           CImageuc;
typedef CImage<size_t>                  CImagest;
typedef CImage<int>                     CImagei;
typedef CImage<unsigned int>            CImageui;
typedef CImage<bool>                    CImageb;

typedef CImage<CColor3f>                CImage3f;
typedef CImage<CColor3d>                CImage3d;
typedef CImage<CColor3c>                CImage3c;
typedef CImage<CColor3uc>               CImage3uc;
typedef CImage<CColor3i>                CImage3i;
typedef CImage<CColor3ui>               CImage3ui;

#endif // !defined(CIMAGE_H)
