#if !defined(CVECTORND_H)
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
#define CVECTORND_H

#pragma once

#include "../Containers/Block1D.h"

/*!\brief Une classe pour gerer un vecteur de dimension N.*/
template <typename T, size_t N>
class CVectorND : public CBlock1D<T,N>
{
protected:

public:
     //!Le constructeur simple.
     CVectorND() : CBlock1D<T,N>(){};

     CVectorND(const T& s0, const T& s1) : CBlock1D<T,N>()
    {
        this->m_Value[0]=s0;
        this->m_Value[1]=s1;
    };

     CVectorND(const T& s0, const T& s1, const T& s2) : CBlock1D<T,N>()
    {
        this->m_Value[0]=s0;
        this->m_Value[1]=s1;
        this->m_Value[2]=s2;
    };

    CVectorND(const T& s0, const T& s1, const T& s2, const T& s3) : CBlock1D<T,N>()
    {
        this->m_Value[0]=s0;
        this->m_Value[1]=s1;
        this->m_Value[2]=s2;
        this->m_Value[3]=s3;
    };

     //!Le constructeur avec initialisation.
     /*!
        \param Source La valeur du vecteur a initialiser.
     */
     CVectorND(const CBlock1D<T,N>& source) : CBlock1D<T,N>(source){};
     CVectorND(const CVectorND<T,N>& source) : CBlock1D<T,N>(source){};
     template <size_t M>
     CVectorND(const CVectorND<T,M>& source) : CBlock1D<T,N>(source){};

     //!Le destructeur
     virtual ~CVectorND() {};

     //!Operateur *.
     /*!
        \brief Cet operateur realise le produit scalaire de deux vecteurs.
        \param V Le vecteur.
        \return Le resultat du produit scalaire V1.V2.
     */
     T operator*(const CVectorND<T,N>& V) const{
                        T val=T(0);
                        size_t p=N;
                        const T *pthis=this->m_Value+N;
                        const T *pV = V;
                        pV+=N;
                        do
                          val+=((*--pthis)*(*--pV));
                        while(--p);
                        return val;};

     //!Operateur *.
     /*!
        \param V La valeur multiplicative.
        \return Le nouveau vecteur.
     */
     inline CVectorND<T,N> operator*(const T& value) const
    {
        CVectorND<T,N> Out(*this);
        return (Out*=value);
    };

     //!Operateur *=.
     /*!
        \param Value La valeur multiplicative.
        \return La nouvelle valeur du vecteur.
     */
     CVectorND<T,N>& operator*=(const T& v)     CBLOCK1D_MACRO_OP_VALUE(*=)


    //!Fonction pour normaliser un vecteur.
    friend CVectorND<T,N> Normalize(const CVectorND<T,N>& V){
                    T norm = V.NormL2();
                    if(norm!=T(0))
                        return V/norm;
                    else
                        return V;};

    //!Fonction pour calculer le produit vectoriel (CVector3D).
    /*!
        \param V Le vecteur pour le produit vectoriel this = this ^ V
    */
    void Cross(const CVectorND<T,N>& V){
                BB_ASSERT_MESSAGE((N==3),"Don't use cross product with ND vector!");
                T vx=this->m_V[0], vy=this->m_V[1], vz=this->m_V[2];
                this->m_V[0] = (vy*V[2]-vz*V[1]);
                this->m_V[1] = (vz*V[0]-vx*V[2]);
                this->m_V[2] = (vx*V[1]-vy*V[0]);
                };

    //!Fonction pour calculer le produit vectoriel.
    /*!
        \param V1 Le premier vecteur.
        \param V2 Le deuxieme vecteur.
        \return Le produit vectoriel : V = V1 ^ V2.
    */
    friend CVectorND<T,N> Cross(const CVectorND<T,N>& V1, const CVectorND<T,N>& V2){
                BB_ASSERT_MESSAGE((N==3),"Don't use cross product with ND vector!");
                CVectorND<T,N> V((V1[1]*V2[2] - V1[2]*V2[1]),
                               (V1[2]*V2[0] - V1[0]*V2[2]),
                               (V1[0]*V2[1] - V1[1]*V2[0]));
                return V;};

};

///Les definitions
typedef CVectorND<float,2>           CVector2Df;
typedef CVectorND<double,2>          CVector2Dd;
typedef CVectorND<char,2>            CVector2Dc;
typedef CVectorND<unsigned char,2>   CVector2Duc;
typedef CVectorND<size_t,2>          CVector2Dst;
typedef CVectorND<int,2>             CVector2Di;
typedef CVectorND<unsigned int,2>    CVector2Dui;

typedef CVectorND<float,3>           CVector3Df;
typedef CVectorND<double,3>          CVector3Dd;
typedef CVectorND<char,3>            CVector3Dc;
typedef CVectorND<unsigned char,3>   CVector3Duc;
typedef CVectorND<size_t,3>          CVector3Dst;
typedef CVectorND<int,3>             CVector3Di;
typedef CVectorND<unsigned int,3>    CVector3Dui;

typedef CVectorND<float,4>           CVector4Df;
typedef CVectorND<double,4>          CVector4Dd;
typedef CVectorND<char,4>            CVector4Dc;
typedef CVectorND<unsigned char,4>   CVector4Duc;
typedef CVectorND<size_t,4>          CVector4Dst;
typedef CVectorND<int,4>             CVector4Di;
typedef CVectorND<unsigned int,4>    CVector4Dui;

#endif // !defined(CVECTORND_H)


