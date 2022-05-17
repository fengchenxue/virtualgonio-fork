#if !defined(DEFINITION_H)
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
#define DEFINITION_H

#pragma once

#include <time.h>
#include <math.h>

//Definition de Epsilon
#ifndef EPS6
#define EPS6         1e-6
#endif

#ifndef EPS8
#define EPS8         1e-8
#endif

#ifndef EPS10
#define EPS10         1e-10
#endif

#ifndef EPS12
#define EPS12         1e-12
#endif

#ifndef EPS20
#define EPS20        1e-20
#endif

#ifndef EPS150
#define EPS150        1e-150
#endif

#ifndef INF20
#define INF20         1e20
#endif // INF20

//Definition de la valeur maximale d'un reel
#ifndef MAX_REAL_NUMBER
#define MAX_REAL_NUMBER 1E300
#endif

//Definition de la valeur minimale d'un reel
#ifndef MIN_REAL_NUMBER
#define MIN_REAL_NUMBER 1E-300
#endif

//Definition de Pi
#ifndef PI
#define PI			3.141592653589793238462643383279502884197
#endif

//Definition de PI2
#ifndef PI2
#define PI2         6.283185307179586476925286766559005768394
#endif

//Definition de PI_2
#ifndef PI_2
#define PI_2        1.570796326794896619231321691639751442099
#endif

//Definition du nombre d'or
#ifndef GOLDRATIO
#define GOLDRATIO   1.61803398875
#endif

namespace BBDef
{
    //Definition de la fonction max
    template <typename T>
    inline T Max(const T& v1, const T& v2)
    {
        if(v1>v2) return v1;
        else return v2;
    }

    //Definition de la fonction max3
    template <typename T>
    inline T Max(const T& v1, const T& v2, const T& v3)
    {
        return Max(v1,Max(v2,v3));
    }

    //Definition de la fonction max4
    template <typename T>
    inline T Max(const T& v1, const T& v2, const T& v3, const T& v4)
    {
        return Max(v1,v2,Max(v3,v4));
    }

    //Definition de la fonction min
    template <typename T>
    inline T Min(const T& v1, const T& v2)
    {
        if(v1>v2) return v2;
        else return v1;
    }

    //Definition de la fonction min3
    template <typename T>
    inline T Min(const T& v1, const T& v2, const T& v3)
    {
        return Min(v1,Min(v2,v3));
    }

    //Definition de la fonction min4
    template <typename T>
    inline T Min(const T& v1, const T& v2, const T& v3, const T& v4)
    {
        return Min(v1,v2,Min(v3,v4));
    }

    //Definition de la fonction Clamp
    template <typename T>
    inline T Clamp(const T& v, const T& vmin, const T& vmax)
    {
        return Min<T>(vmax,Max<T>(vmin,v));
    }

    //Definition de la fonction sign
    template <typename T>
    inline T Sign(const T& v)
    {
        if(v<T(0))
            return T(-1);
        else
            return T(1);
    }

    template <typename T>
    inline T Sign(const T& v, const T& s)
    {
        if(s>=T(0))
        {
            if(v<T(0))
                return -v;
            else
                return v;
        }
        else
        {
            if(v<T(0))
                return v;
            else
                return -v;
        }
    }

    template <typename T>
    inline bool IsNeg(const T& v)
    {
        return v<T(0);
    }

    template <typename T>
    inline bool IsPos(const T& v)
    {
        return v>T(0);
    }

    //Fonction de swap
    template <typename T>
    inline void Swap(T& v1, T& v2)
    {
        T tmp=v1;
        v1=v2;
        v2=tmp;
    }

    //Convertion de deg -> rad
    static const double dtr=PI/180.0;
    inline double DegToRad(double a)
    {
        return (a*dtr);
    }

    //Convertion de rad -> deg
    static const double rtd=180.0/PI;
    inline double RadToDeg(double a)
    {
        return (a*rtd);
    }

    //Definition d'un mot.
    typedef unsigned long BBLWORD;

    static const unsigned int SIZE_BBLWORD=sizeof(BBLWORD)*8;

    //!Fonction pour calculer un nombre approche.
    template <typename T>
    T RoundH(T v, unsigned int n)
    {
        T coef=10.0;
        for(size_t c=1; c<n; c++)
            coef*=10.0;
        v*=coef;
        int istack=(int)round(v);
        return T(istack)/coef;
    }

    //!Fonction pour calculer le carre
    template <typename T>
    inline T Sqr(const T& v)
    {
        return v*v;
    }

    //!Fonction pour calculer le factorielle d'un nombre
    inline size_t Fact(size_t n){
        size_t k=1;
        while(n>1) k *= n--;
        return k;
    };


} //namespace BBDef

#endif // !defined(DEFINITION_H)
