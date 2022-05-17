#if !defined(CCOLORN_H)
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
#define CCOLORN_H

#pragma once

#include <math.h>
#include <iostream>

#include "../Containers/Block1D.h"

/*!\brief Une classe pour gerer une couleur.*/
template <typename T, size_t N>
class CColorN : public CBlock1D<T,N>
{
protected:

public:
     //!Le constructeur simple.
     CColorN() : CBlock1D<T,N>()
     {
        size_t p=N;
        T *pdata=this->m_Value+N;
        do
            (*--pdata)=T(0);
        while(--p);
     };

     //!Le constructeur avec initialisation.
     /*!
        \param c Un pointeur sur la nouvelle couleur
     */
     CColorN(const T* c)
     {
        size_t p=N;
        T *pdata=this->m_Value+N;
        do
            (*--pdata)=c[--p];
        while(p);
    };

    CColorN(T s0, T s1, T s2, T s3) : CBlock1D<T,N>()
    {
        this->m_Value[0]=s0;
        this->m_Value[1]=s1;
        this->m_Value[2]=s2;
        this->m_Value[3]=s3;
    };

    CColorN(T s0, T s1, T s2) : CBlock1D<T,N>()
    {
        this->m_Value[0]=s0;
        this->m_Value[1]=s1;
        this->m_Value[2]=s2;
    };

    CColorN(T s) : CBlock1D<T,N>()
    {
        size_t p=N;
        T *pdata=this->m_Value+N;
        do
            (*--pdata)=s;
        while(--p);
    };

     //!Le constructeur avec initialisation.
     /*!
        \param source L'objet couleur a copier dans le nouveau.
     */
     CColorN(const CBlock1D<T,N>& source) : CBlock1D<T,N>(source){};
     CColorN(const CColorN<T,N>& source) : CBlock1D<T,N>(source){};
     template <size_t M>
     CColorN(const CColorN<T,M>& source) : CBlock1D<T,N>(source){};


     //!Le destructeur
     virtual ~CColorN() {};

    //!Operateur =
    /*!
       \brief Fixe toutes les tailles a la meme valeur.
       \param Source Le CColorN a assigner.
       \return Le nouveau CColorN.
    */
    inline CColorN<T,N>& operator=(const T& source)
    {
        this->CBlock1D<T,N>::operator=(source);
        return *this;
    };

    //!Operator =
    inline CColorN<T,N>& operator=(const CBlock1D<T,N>& source)
    {
        this->CBlock1D<T,N>::operator=(source);
        return *this;
    };

    template <size_t M>
    inline CColorN<T,N>& operator=(const CBlock1D<T,M>& source)
    {
        this->CBlock1D<T,N>::operator=(source);
        return *this;
    }

    //!Operateur <
     inline bool operator<(const CColorN<T,N>& Source) const{
                      return this->GetMean()<Source.GetMean();};

    //!Operateur <=
     inline bool operator<=(const CColorN<T,N>& Source) const{
                      return this->GetMean()<=Source.GetMean();};

    //!Operateur >
     inline bool operator>(const CColorN<T,N>& Source) const{
                      return this->GetMean()>Source.GetMean();};

    //!Operateur >=
     inline bool operator>=(const CColorN<T,N>& Source) const{
                      return this->GetMean()>=Source.GetMean();};

///Standard color definition
//    static const CColorN<T,N> White;

};

///Les definitions
typedef CColorN<float,3>            CColor3f;
typedef CColorN<double,3>           CColor3d;
typedef CColorN<char,3>             CColor3c;
typedef CColorN<unsigned char, 3>   CColor3uc;
typedef CColorN<size_t, 3>          CColor3st;
typedef CColorN<int, 3>             CColor3i;
typedef CColorN<unsigned int, 3>    CColor3ui;

typedef CColorN<float,4>            CColor4f;
typedef CColorN<double,4>           CColor4d;
typedef CColorN<char,4>             CColor4c;
typedef CColorN<unsigned char, 4>   CColor4uc;
typedef CColorN<size_t, 4>          CColor4st;
typedef CColorN<int, 4>             CColor4i;
typedef CColorN<unsigned int, 4>    CColor4ui;

//template <typename T, size_t N>
//const CColorN<T,N> CColorN<T,N>::White(T(255),T(255),T(255));
//template <>
//const CColor3f CColor3f::White(1.0f,1.0f,1.0f);
//template <>
//const CColor3d CColor3d::White(1.0,1.0,1.0);

#endif // !defined(CCOLORN_H)

