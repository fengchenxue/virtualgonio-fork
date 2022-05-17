#if !defined(CARRAY1D_H)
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
#define CARRAY1D_H

#pragma once

#include <iostream>
#include "ArrayND.h"
#include "SizeND.h"

enum{
    ARRAY1D_RESIZE_CENTER,  /*!<Les donnes sont au centre apres la nouvelle taille.*/
    ARRAY1D_RESIZE_LEFT, /*!<Les donnes sont a gauche apres la nouvelle taille.*/
    ARRAY1D_RESIZE_RIGHT,/*!<Les donnes sont a droite apres la nouvelle taille.*/
};

/*!
   \brief Une classe pour gerer un vecteur.
*/
template <typename T>
class CArray1D : public CArrayND<T,1>
{
protected:

public:
    //!Le constructeur simple.
    CArray1D() : CArrayND<T,1>() {};

    //!Le constructeur avec initialisation.
    /*!
       \param nSize Le nombre de valeurs dans le vecteur.
    */
    CArray1D(const size_t nSize) : CArrayND<T,1>(CSize1D(nSize)) {};

    //!Le constructeur avec initialisation.
    /*!
       \param size Le nombre de valeurs dans le vecteur.
    */
    CArray1D(const CSizeND<1>& size) : CArrayND<T,1>(size) {};

    //!Le constructeur avec initialisation.
    /*!
       \param Source Le vecteur a initialiser dans la classe.
    */
    CArray1D(const CArrayND<T,1>& Source) : CArrayND<T,1>(Source) {};

    //!Le destructeur.
    virtual ~CArray1D() {};

    //!Operateur <<
    /*!
       \brief Cette operateur imprime le vecteur
       \param o La sortie d'impression (ecran ou fichier)
       \param Source Le vecteur a imprimer
       \return L'impression
    */
    friend std::ostream & operator<<(std::ostream & o,const CArray1D& Source)
    {
        size_t i = 0;
        while (i<Source.GetFullSize()) o << Source[i++] << " ";
        return o;
    };


    //!Fonction pour effectuer un retournement de la matrice.
    void Flip()
    {
        T tmp;
        size_t sizearray=this->m_Size[0];
        size_t sizearray2=sizearray>>1;
        for(size_t p=0; p<sizearray2; p++)
        {
            tmp=(*this)(p);
            (*this)(p)=(*this)(sizearray-p-1);
            (*this)(sizearray-p-1)=tmp;
        }
    };


    //!Fonction pour intervertir deux valeurs.
    /*!
       \param i La position de la 1er valeur.
       \param j La position de la 2eme valeur.
    */
    void Swap(size_t i, size_t j)
    {
        BB_ASSERT(i<this->GetFullSize() && j<this->GetFullSize());
        T tmp = *(this->m_Value+i);
        *(this->m_Value+i) = *(this->m_Value+j);
        *(this->m_Value+j) = tmp;
    };


    //!Fonction pour changer la taille de l'array.
    /*!
       \brief Cette methode autorise uniquement des tailles
       inferieures a l'originale.
       \param start La premiere valeur conservee.
       \param end La derniere valeur conservee.
    */
    void Resize(const size_t start, const size_t end)
    {
        //if(start>end)
        //    return;
        BB_ASSERT(start<end);
        size_t s=BBDef::Max(size_t(0),start);
        size_t e=BBDef::Min(this->GetFullSize()-1,end);
        if((e-s)==this->GetFullSize()-1)
            return;
        //Allocation de la nouvelle matrice
        CArray1D<T> NewM(e-s+1);
        for(size_t p=s; p<=e; p++)
            NewM(p-s) = this->m_Value[p];
        //Place la nouvelle matrice dans l'actuelle
        *this = NewM;
    };

    //!Fonction pour changer la taille de l'array.
    /*!
        \brief Cette fonction autorise des tailles superieures a l'originale.
        \param size La nouvelle taille.
        \param type La position des donnees (avec des zeros si plus grand
                                             ou donnees conservees si plus petit.)
    */
    void Resize(const CSize1D& size, unsigned char type=ARRAY1D_RESIZE_LEFT) //ARRAY1D_RESIZE_LEFT for the compatibility with old code...)
    {
        CArray1D<T> newA(size);
        newA.SetZero();
        //Les positions de depart
        T *pold;
        T *pnew;
        //Le nombre de valeur a recopier
        size_t npc=BBDef::Min(this->m_Size[0],size[0]);
        //La variation
        int nDif=int(size[0])-int(this->m_Size[0]);
        //La valeur a ajouter par rapport au debut de chaque array
        size_t poldstart,pnewstart;
        switch(type)
        {
        case ARRAY1D_RESIZE_CENTER:
                poldstart=BBDef::Max(-nDif,0)>>1;
                pnewstart=BBDef::Max(nDif,0)>>1;
                break;
        case ARRAY1D_RESIZE_LEFT:
                poldstart=0;
                pnewstart=0;
                break;
        case ARRAY1D_RESIZE_RIGHT:
                poldstart=BBDef::Max(-nDif,0);
                pnewstart=BBDef::Max(nDif,0);
                break;
        default:
                BB_ASSERT(true);
                poldstart=0;//Eviter un warning
                pnewstart=0;
                break;
        }
        pold=this->m_Value+poldstart;
        pnew=newA.m_Value+pnewstart;
        for(size_t p=0; p<npc;p++)
        {
            (*pnew) = (*pold);
            pnew++;
            pold++;
        }
        *this = newA;};

};

///Les definitions
typedef CArray1D<float>         CArray1Df;
typedef CArray1D<double>        CArray1Dd;
typedef CArray1D<char>          CArray1Dc;
typedef CArray1D<unsigned char> CArray1Duc;
typedef CArray1D<int>           CArray1Di;
typedef CArray1D<unsigned int>  CArray1Dui;
typedef CArray1D<size_t>        CArray1Dst;

#endif // !defined(CARRAY1D_H)
