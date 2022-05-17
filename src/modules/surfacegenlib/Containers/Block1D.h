#if !defined(CBLOCK1D_H)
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
#define CBLOCK1D_H

#pragma once

#include <stdarg.h>
#include <iostream>

#include "../BBAssert.h"
#include "../Definition.h"

//!\brief Un classe pour gerer un block de donnees 1D de taille N.
template <typename T,  size_t N>
class CBlock1D
{
//Les variables internes
protected:
    T m_Value[N]; /*!<Les donnees du block.*/

//Les fonctions internes
protected:

//Les fonctions publiques
public:
    //!Le constructeur simple.
    CBlock1D()
    {
    };

    //!Le constructeur avec initialisation.
    /*!
       \param Source Le tableau a initialiser dans la classe.
    */
    CBlock1D(const CBlock1D<T,N>& source)
    {
        size_t p=N;
        T *pdata=m_Value+N;
        const T *psource=source.m_Value+N;
        do
        {
            (*--pdata)=(*--psource);
        }
        while(--p);
    };

    template <size_t M>
    CBlock1D(const CBlock1D<T,M>& source)
    {
        size_t p=BBDef::Min(N,M);
        size_t np = (p==N) ? 0 : N-M;
        T *pdata=this->m_Value;
        const T *psource=source;
        while(p--)
            (*pdata++)=(*psource++);
        while(np--)
            (*pdata++)=T(0);
    };

    //!Fonction pour obtenir la taille.
    inline size_t GetSize() {return N;};

    //!Operateur []
    /*!
       \param n La position dans le block (n<N).
    */
    inline T& operator[](size_t n)
    {
        BB_ASSERT(n < N);
        return *(this->m_Value+n);
    };

    //!Operateur []
    /*!
       \param n La position dans le block (n<N).
    */
    inline T& operator[](int n)
    {
        BB_ASSERT(size_t(n) < N);
        return *(this->m_Value+n);
    };

    //!Operateur []
    /*!
       \param n La position dans le block (n<N).
    */
    inline const T& operator[](size_t n) const
    {
        BB_ASSERT(n < N);
        return *(this->m_Value+n);
    };

    //!Operateur []
    /*!
       \param n La position dans le block (n<N).
    */
    inline const T& operator[](int n) const
    {
        BB_ASSERT(size_t(n) < N);
        return *(this->m_Value+n);
    };

    //!Operateur ()
    /*!
       \param n La position dans le block (n<N).
    */
    inline T& operator()(size_t n)
    {
        BB_ASSERT(n < N);
        return *(this->m_Value+n);
    };

    //!Operateur ()
    /*!
       \param n La position dans le block (n<N).
    */
    inline const T& operator()(size_t n) const
    {
        BB_ASSERT(n < N);
        return *(this->m_Value+n);
    };

    //!Fonction pour fixer a zero toutes les valeurs
    inline void Zero()
    {
        size_t p=N;
        T *pdata=m_Value+N;
        do
        {
            (*--pdata)=T(0);
        }
        while(--p);
    };

    //!Operateur = += -= *= /=
#define CBLOCK1D_MACRO_OP_SOURCE(op)            \
    {                                           \
        size_t p=N;                             \
        T *pdata=m_Value+N;                     \
        const T *psource = source.m_Value+N;    \
        do                                      \
            (*--pdata) op (*--psource);         \
        while(--p);                             \
        return *this;                           \
    }
    inline CBlock1D<T,N>& operator=(const CBlock1D<T,N>& source)    CBLOCK1D_MACRO_OP_SOURCE(=)
    inline CBlock1D<T,N>& operator-=(const CBlock1D<T,N>& source)   CBLOCK1D_MACRO_OP_SOURCE(-=)
    inline CBlock1D<T,N>& operator+=(const CBlock1D<T,N>& source)   CBLOCK1D_MACRO_OP_SOURCE(+=)
    inline CBlock1D<T,N>& operator*=(const CBlock1D<T,N>& source)   CBLOCK1D_MACRO_OP_SOURCE(*=)
    inline CBlock1D<T,N>& operator/=(const CBlock1D<T,N>& source)   CBLOCK1D_MACRO_OP_SOURCE(/=)

#define CBLOCK1D_MACRO_OP_VALUE(op)             \
    {                                           \
        size_t p=N;                             \
        T *pdata=this->m_Value+N;               \
        do                                      \
            (*--pdata) op v;                    \
        while(--p);                             \
        return *this;                           \
    }
    inline CBlock1D<T,N>& operator=(const T& v)     CBLOCK1D_MACRO_OP_VALUE(=)
    inline CBlock1D<T,N>& operator+=(const T& v)    CBLOCK1D_MACRO_OP_VALUE(+=)
    inline CBlock1D<T,N>& operator-=(const T& v)    CBLOCK1D_MACRO_OP_VALUE(-=)
    inline CBlock1D<T,N>& operator*=(const T& v)    CBLOCK1D_MACRO_OP_VALUE(*=)
    inline CBlock1D<T,N>& operator/=(const T& v)    CBLOCK1D_MACRO_OP_VALUE(/=)

    template <size_t M>
    inline CBlock1D<T,N>& operator=(const CBlock1D<T,M>& source)
    {
        size_t p=BBDef::Min(N,M);
        T *pdata=this->m_Value;
        const T *psource=source;
        while(p--)
            (*pdata++)=(*psource++);
        return *this;
    };

    //!Operateur + - * /
    inline CBlock1D<T,N> operator+(const CBlock1D<T,N>& source) const
    {
        CBlock1D<T,N> Out(*this);
        return (Out+=source);
    };

    inline CBlock1D<T,N> operator-(const CBlock1D<T,N>& source) const
    {
        CBlock1D<T,N> Out(*this);
        return (Out-=source);
    };

    inline CBlock1D<T,N> operator*(const CBlock1D<T,N>& source) const
    {
        CBlock1D<T,N> Out(*this);
        return (Out*=source);
    };

    inline CBlock1D<T,N> operator/(const CBlock1D<T,N>& source) const
    {
        CBlock1D<T,N> Out(*this);
        return (Out/=source);
    };

    inline CBlock1D<T,N> operator+(const T& value) const
    {
        CBlock1D<T,N> Out(*this);
        return (Out+=value);
    };

    inline CBlock1D<T,N> operator-(const T& value) const
    {
        CBlock1D<T,N> Out(*this);
        return (Out-=value);
    };

    inline CBlock1D<T,N> operator*(const T& value) const
    {
        CBlock1D<T,N> Out(*this);
        return (Out*=value);
    };

    inline CBlock1D<T,N> operator/(const T& value) const
    {
        CBlock1D<T,N> Out(*this);
        return (Out/=value);
    };

    //!Operateur == !=
    inline bool operator==(const CBlock1D<T,N>& source) const
    {
        size_t p=N;
        const T *pdata=m_Value+N;
        const T *psource = source.m_Value+N;
        do
        {
            if((*--pdata)!=(*--psource))
                return false;
        }
        while(--p);
        return true;
    };

    inline bool operator!=(const CBlock1D<T,N>& source) const
    {
        return !((*this)==source);
    };

    //!Operateur de conversion TBlock1D vers T*
    inline operator const T* (void) const
    {
        return m_Value;
    };

    //!Fonction pour fixer les valeurs
    inline void Set(const T& v0, const T& v1)
    {
        BB_ASSERT(1 < N);
        m_Value[0]=v0;
        m_Value[1]=v1;
    };

    inline void Set(const T& v0, const T& v1, const T& v2)
    {
        BB_ASSERT(2 < N);
        m_Value[0]=v0;
        m_Value[1]=v1;
        m_Value[2]=v2;
    };

    inline void Set(const T& v0, const T& v1, const T& v2, const T& v3)
    {
        BB_ASSERT(3 < N);
        m_Value[0]=v0;
        m_Value[1]=v1;
        m_Value[2]=v2;
        m_Value[3]=v3;
    };

    //!Fonction pour clamper les valeurs.
    /*!
        \param vmin La valeur minimale.
        \param vmax La valeur maximale.
    */
    inline void Clamp(const T& vmin, const T& vmax)
    {
        BB_ASSERT(vmin<=vmax);
        size_t p=N;
        T *pdata=m_Value+N;
        T data;
        do
        {
            data=(*--pdata);
            (*pdata) = BBDef::Clamp(data,vmin,vmax);
        }
        while(--p);
    };

    //!Fonction pour obtenir la valeur maximale.
    inline T GetMax() const
    {
        BB_ASSERT(N!=0);
        size_t p=N;
        const T *pdata=m_Value+N;
        T mx=(*--pdata); --p;
        do
            mx = BBDef::Max(*--pdata,mx);
        while(--p);
        return mx;
    };

    //!Fonction pour obtenir la valeur minimale.
    inline T GetMin() const
    {
        BB_ASSERT(N!=0);
        size_t p=N;
        const T *pdata=m_Value+N;
        T mn=(*--pdata); --p;
        do
            mn = BBDef::Min(*--pdata,mn);
        while(--p);
        return mn;
    };

    //!Fonction pour obtenir la somme des valeurs.
    inline T GetSum() const
    {
        T sum=T(0);
        size_t p=N;
        const T *pdata=m_Value+N;
        do
            sum+=(*--pdata);
        while(--p);
        return sum;
    }

    //!Fonction pour obtenir la moyenne des valeurs.
    inline T GetMean() const
    {
        return this->GetSum()/T(N);
    };

    //!Fonction pour obtenir la multiplication des valeurs.
    inline T GetMul() const
    {
        T mul=T(1);
        size_t p=N;
        const T *pdata=m_Value+N;
        do
            mul*=(*--pdata);
        while(--p);
        return mul;
    }

    //!Fonction pour calculer la norme L1
    inline T NormL1() const
    {
        T norm=T(0);
        size_t p=N;
        const T *pdata=m_Value+N;
        do
        {
            --pdata;
            norm+=BBDef::Sign<T>(*pdata)*(*pdata);
        }
        while(--p);
        return norm;
    };

    //!Fonction pour calculer le carre de la norme L2
    inline T SqrNormL2() const
    {
        T norm=T(0);
        size_t p=N;
        const T *pdata=m_Value+N;
        do
        {
            --pdata;
            norm+=(*pdata)*(*pdata);
        }
        while(--p);
        return norm;
    };

    //!Fonction pour calculer le carre de la norme L2
    inline T NormL2() const
    {
        return T(sqrt(SqrNormL2()));
    };

    //!Fonction pour calculer la norme Linf
    inline T NormLinf() const
    {
        size_t p=N;
        const T *pdata=m_Value+N-1;
        T norm=BBDef::Sign<T>(*pdata)*(*pdata);
        while(--p)
        {
            --pdata;
            norm=BBDef::Max(BBDef::Sign<T>(*pdata)*(*pdata),norm);
        }
        return norm;
    };

    //!Fonction pour normaliser les valeurs
    inline void Normalize()
    {
        T norm=this->NormL2();
        BB_ASSERT(norm!=T(0));
        (*this)/=norm;
    };

    friend CBlock1D<T,N> Normalize(const CBlock1D<T,N>& source)
    {
        T norm=source.NormL2();
        BB_ASSERT(norm!=T(0));
        return source/norm;
    };

    //!Operateur <<
    /*!
       \brief Cette operateur imprime le block
       \param o La sortie d'impression (ecran ou fichier)
       \param Source Le mot imprimer
       \return L'impression
    */
    friend std::ostream & operator<<(std::ostream & o,const CBlock1D<T,N>& Source)
    {
        size_t i = 0;
        while (i<N) o << *(Source.m_Value+(i++)) << "\t";
        return o;
    };
};

#endif // !defined(CBLOCK1D_H)
