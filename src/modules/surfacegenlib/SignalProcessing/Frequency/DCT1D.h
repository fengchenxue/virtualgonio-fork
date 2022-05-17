#if !defined(CDCT1D_H)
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
#define CDCT1D_H

#pragma once

#include "../../Definition.h"
#include "../../Containers/Array1D.h"

#include "FFT1D.h"

template <typename T>
class CDCT1D
{
//Variables internes
protected:
    size_t m_Size;                              /*!<La taille du signal actuellement traite.*/

    CFFT1D<CComplex<T>,T> m_CoreFFT;                      /*!<La FFT pour faire les calculs de DCT.*/
    CArray1D<CComplex<T> > m_WTable;            /*!<Les poids pour obtenir la DCT a partir de DFT.*/
    CArray1D<CComplex<T> > m_FFTout;            /*!<Les donnees en sortie de la FFT.*/
    CArray1D<CComplex<T> > m_DataFFT;                      /*!<Les donnees en entree de la FFT.*/

    bool m_bDirect;                             /*!<Un indicateur sur le sens pour Wtable.*/

    CArray1D<T> m_DataOut;                      /*!<Les donnees de sorties.*/
//Fonctions internes
protected:
    void MakeWTable(size_t size){
            CComplex<T> jc=CComplex<T>::J_COMPLEX,jt;
            T n2=T(size<<1);
            T pi2n=-PI/n2;
            CComplex<T> jcpi2n=pi2n*jc;
            T sn2=T(1.0)/sqrt(n2);
            for(size_t p=0; p<size; p++)
            {
                jt=T(p)*jcpi2n;
                m_WTable(p)=exp(jt)*sn2;
            }
            m_WTable(0)/=sqrt(2.0);};

    void iMakeWTable(size_t size){
            CComplex<T> jc=CComplex<T>::J_COMPLEX,jt;
            T n2=T(size<<1);
            T pi2n=PI/n2;
            CComplex<T> jcpi2n=pi2n*jc;
            T sn2=sqrt(n2);
            for(size_t p=0; p<size; p++)
            {
                jt=T(p)*jcpi2n;
                m_WTable(p)=exp(jt)*sn2;
            }
            if((size%2)==1)
                m_WTable(0)*=sqrt(2.0);
            else
                m_WTable(0)/=sqrt(2.0);
            };


    void Initialize(size_t size, bool bid){
            if(m_Size!=size)
            {
                m_Size=size;
                m_WTable.Allocation(size);
                m_DataOut.Allocation(size);
                if((size%2)==1)
                    m_DataFFT.Allocation(size<<1);
                else
                    m_DataFFT.Allocation(size);

                m_bDirect=bid;
                if(m_bDirect)
                    MakeWTable(size);
                else
                    iMakeWTable(size);

            }
            else if(bid!=m_bDirect)
            {
               m_bDirect=bid;
               if(m_bDirect)
                    MakeWTable(size);
                else
                    iMakeWTable(size);
            }};

//Fonctions externes
public:
    //!Le constructeur
    CDCT1D() {
            m_Size=0;};

    //!Fonction pour calculer la DCT d'un signal.
    /*!
        \param signal Le signal a transformer.
        \return Le signal de sortie transforme.
    */
    const CArray1D<T>& DCT(const CArray1D<T>& signal){
                size_t sizesignal=signal.GetFullSize();
                Initialize(sizesignal,true);
                if((sizesignal%2)==1)
                {
                    size_t s2=(sizesignal<<1)-1;
                    for(size_t p=0; p<sizesignal; p++)
                    {
                        m_DataFFT(p)=signal(p);
                        m_DataFFT(s2-p)=signal(p);
                    }
                    m_FFTout=m_CoreFFT.FFT(m_DataFFT);
                    for(size_t p=0; p<sizesignal; p++)
                        m_DataOut(p)=(m_FFTout(p)*m_WTable(p));
                }
                else
                {
                    size_t s_2=sizesignal>>1;
                    size_t s1=sizesignal-1;
                    size_t pp=0;
                    for(size_t p=0; p<s_2; p++)
                    {
                        m_DataFFT(p)=signal(pp);
                        m_DataFFT(s1-p)=signal(pp+1);
                        pp+=2;
                    }
                    m_FFTout=m_CoreFFT.FFT(m_DataFFT);
                    for(size_t p=0; p<sizesignal; p++)
                        m_DataOut(p)=(m_FFTout(p)*m_WTable(p)*T(2.0));
                }
                return m_DataOut;};

    //!Fonction pour calculer la DCT inverse d'un signal.
    /*!
        \param signal Le signal a transformer.
        \return Le signal de sortie transforme.
    */
    const CArray1D<T>& iDCT(const CArray1D<T>& signal){
                size_t sizesignal=signal.GetFullSize();
                Initialize(sizesignal,false);
                if((sizesignal%2)==1)
                {
                    for(size_t p=0; p<sizesignal; p++)
                        m_DataFFT(p)=signal(p)*m_WTable(p);
                    CComplex<T> jc(T(0.0),T(-1.0));
                    size_t pp=1;
                    for(size_t p=sizesignal-1; p>0; p--)
                    {
                        m_DataFFT(sizesignal+pp)=m_WTable(pp)*signal(p)*jc;
                        pp++;
                    }
                    m_DataFFT(sizesignal)=CComplex<T>(T(0.0),T(0.0));
                    m_FFTout=m_CoreFFT.iFFT(m_DataFFT);
                    for(size_t p=0; p<sizesignal; p++)
                        m_DataOut(p)=m_FFTout(p);
                }
                else
                {
                    for(size_t p=0; p<sizesignal; p++)
                        m_DataFFT(p)=signal(p)*m_WTable(p);
                    m_FFTout=m_CoreFFT.iFFT(m_DataFFT);
                    size_t s_2=sizesignal>>1;
                    size_t s1=sizesignal-1;
                    size_t pp=0;
                    for(size_t p=0; p<s_2; p++)
                    {
                        m_DataOut(pp)=m_FFTout(p);
                        m_DataOut(pp+1)=m_FFTout(s1-p);
                        pp+=2;
                    }
                }
                return m_DataOut;};

};

#endif //CDCT1D_H
