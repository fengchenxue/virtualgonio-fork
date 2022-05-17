#if !defined(CWINDOWFUNCTION_H)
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
#define CWINDOWFUNCTION_H

#pragma once

#include "../../Definition.h"

namespace WindowFunc
{
    template <typename T>
    CArray1D<T> Hann(size_t N){
            CArray1D<T> w(N);
            T N1=PI2/(T(N)-1.0);
            for(size_t p=0; p<N; p++)
                w(p)=0.5-0.5*cos(N1*T(p));
            return w;};

    template<typename T>
    CArray1D<T> Hamming(size_t N){
            CArray1D<T> w(N);
            T N1=PI2/(T(N)-1.0);
            for(size_t p=0; p<N; p++)
                w(p)=0.54-0.46*cos(T(p)*N1);
            return w;};

    template <typename T> //L= N ; N+1 or N-1
    CArray1D<T> Triangular(size_t N, size_t L){
            CArray1D<T> w(N);
            double L2=2.0/T(L);
            double N1=T(N-1)/2.0;
            for(size_t p=0; p<N; p++)
                w(p)=1.0-fabs(p-N1)*L2;
            return w;};

    template <typename T>
    CArray1D<T> Welch(size_t N){
            CArray1D<T> w(N);
            double N1=T(N-1)/2.0;
            double N2=2.0/T(N+1);
            for(size_t p=0; p<N; p++)
            {
                double wp=T(p-N1)*N2;
                w(p)=1.0-wp*wp;
            }
            return w;};

    template <typename T>
    CArray1D<T> Blackman(size_t N){
            CArray1D<T> w(N);
            T N1=PI2/(T(N)-1.0);
            T a0=7938.0/18608.0;
            T a1=9240.0/18608.0;
            T a2=1430.0/18608.0;
            for(size_t p=0; p<N; p++)
            {
                T tp=T(p)*N1;
                w(p)=a0-a1*cos(tp)+a2*cos(2.0*tp);
            }
            return w;};

    template <typename T>
    CArray1D<T> Nuttal(size_t N){
            CArray1D<T> w(N);
            T N1=PI2/(T(N)-1.0);
            for(size_t p=0; p<N; p++)
            {
                T tp=T(p)*N1;
                w(p)=0.355768
                    -0.487396*cos(tp)
                    +0.144232*cos(2.0*tp)
                    -0.012604*cos(3.0*tp);
            }
            return w;};

    template <typename T>
    CArray1D<T> BlackmanHarris(size_t N){
            CArray1D<T> w(N);
            T N1=PI2/(T(N)-1.0);
            for(size_t p=0; p<N; p++)
            {
                T tp=T(p)*N1;
                w(p)=0.35875
                    -0.48829*cos(tp)
                    +0.14128*cos(2.0*tp)
                    -0.01168*cos(3.0*tp);
            }
            return w;};

    template <typename T>
    CArray1D<T> FlatTop(size_t N){
            CArray1D<T> w(N);
            T N1=PI2/(T(N)-1.0);
            for(size_t p=0; p<N; p++)
            {
                T tp=T(p)*N1;
                w(p)=1.0
                    -1.93*cos(tp)
                    +1.29*cos(2.0*tp)
                    -0.388*cos(3.0*tp)
                    +0.028*cos(4.0*tp);
            }
            return w;};

    template <typename T>
    CArray1D<T> CosinePower(size_t N, T alpha){
            CArray1D<T> w(N);
            T N1=PI/(T(N)-1.0);
            for(size_t p=0; p<N; p++)
                w(p)=pow(cos(T(p)*N1-PI_2),alpha);
            return w;};

    template <typename T> //sigma<=0.5
    CArray1D<T> Gaussian(size_t N, T sigma){
            CArray1D<T> w(N);
            T N1=(T(N)-1.0)/2.0;
            T N1s=1.0/(N1*sigma);
            for(size_t p=0; p<N; p++)
            {
                T tp=(T(p)-N1)*N1s;
                w(p)=exp(-0.5*tp*tp);
            }
            return w;};

    template <typename T> //sigmat<0.14*N
    CArray1D<T> ApproxConfinedGaussian(size_t N, T sigmat){
            CArray1D<T> w(N);
            T N1=(T(N)-1.0)/2.0;
            T s2=1.0/(2.0*sigmat);
            T ta0=(-0.5-N1)*s2;
            T a0=exp(-ta0*ta0);
            T ta1=(-0.5+T(N)-N1)*s2;
            T a1=exp(-ta1*ta1);
            T ta2=(-0.5-T(N)-N1)*s2;
            T a2=exp(-ta2*ta2);
            T a012=a0/(a1+a2);
            for(size_t p=0; p<N; p++)
            {
                T Gnp=(T(p)-N1)*s2;
                T Gn=exp(-Gnp*Gnp);
                T GnNp0=(T(p)+T(N)-N1)*s2;
                T GnN0=exp(-GnNp0*GnNp0);
                T GnNp1=(T(p)-T(N)-N1)*s2;
                T GnN1=exp(-GnNp1*GnNp1);
                w(p)=Gn-a012*(GnN0-GnN1);
            }
            return w;};
};

#endif // !defined(CWINDOWFUNCTION_H)
