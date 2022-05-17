#if !defined(CPOINTND_H)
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
#define CPOINTND_H

#pragma once

#include <iostream>
#include <math.h>

#include "../Containers/Block1D.h"

/*!\brief Une classe pour gerer un point de dimension N.*/
template <typename T, size_t N>
class CPointND : public CBlock1D<T,N>
{
protected:


public:
	//!Le constructeur simple.
	CPointND() : CBlock1D<T,N>(){};

	 //!Le constructeur avec initialisation.
     /*!
        \param c Un pointeur sur le nouveau point
     */
     CPointND(const T* c)
     {
        size_t p=N;
        T *pdata=this->m_Value+N;
        do
            (*--pdata)=c[--p];
        while(p);
    };

    CPointND(const T& s0, const T& s1, const T& s2, const T& s3) : CBlock1D<T,N>()
    {
        this->m_Value[0]=s0;
        this->m_Value[1]=s1;
        this->m_Value[2]=s2;
        this->m_Value[3]=s3;
    };

    CPointND(const T& s0, const T& s1, const T& s2) : CBlock1D<T,N>()
    {
        this->m_Value[0]=s0;
        this->m_Value[1]=s1;
        this->m_Value[2]=s2;
    };

    CPointND(const T& s0, const T& s1) : CBlock1D<T,N>()
    {
        this->m_Value[0]=s0;
        this->m_Value[1]=s1;
    };

    CPointND(const T& s) : CBlock1D<T,N>()
    {
        size_t p=N;
        T *pdata=this->m_Value+N;
        do
            (*--pdata)=s;
        while(--p);
    };

    //!Le constructeur avec initialisation.
     /*!
        \param source L'objet point a copier dans le nouveau.
     */
     CPointND(const CBlock1D<T,N>& source) : CBlock1D<T,N>(source){};
     explicit CPointND(const CPointND<T,N>& source) : CBlock1D<T,N>(source){};
     template <size_t M>
     CPointND(const CPointND<T,M>& source) : CBlock1D<T,N>(source){};

	//!Le destructeur.
	virtual ~CPointND(){};

    //!Fonction pour calculer la distance entre deux points.
    /*!
       \param P Le point pour calculer la distance.
    */
    inline double GetDistance(const CPointND<T,N>& P0) const {
              double dist=0.0;
              size_t p=N;
              const T *pdata=this->m_Value+N;
              const T *pp0 =P0;
              pp0+=N;
              do
              {
                  double v=double((*--pdata)-(*--pp0));
                  dist += v*v;
              }
              while(--p);
              return sqrt(dist);};

};

///Les definitions
typedef CPointND<float,2>           CPoint2Df;
typedef CPointND<double,2>          CPoint2Dd;
typedef CPointND<char,2>            CPoint2Dc;
typedef CPointND<unsigned char,2>   CPoint2Duc;
typedef CPointND<size_t,2>          CPoint2Dst;
typedef CPointND<int,2>             CPoint2Di;
typedef CPointND<unsigned int,2>    CPoint2Dui;

typedef CPointND<float,3>           CPoint3Df;
typedef CPointND<double,3>          CPoint3Dd;
typedef CPointND<char,3>            CPoint3Dc;
typedef CPointND<unsigned char,3>   CPoint3Duc;
typedef CPointND<size_t,3>          CPoint3Dst;
typedef CPointND<int,3>             CPoint3Di;
typedef CPointND<unsigned int,3>    CPoint3Dui;
#endif // !defined(CPOINTND_H)
