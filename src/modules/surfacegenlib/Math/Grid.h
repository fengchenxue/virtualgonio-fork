#if !defined(GRIDFUNCTION_H)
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
#define GRIDFUNCTION_H

#include <math.h>

#include "../Containers/Array1D.h"
#include "Matrix.h"

namespace Grid
{
    //!Fonction pour generer un vecteur de taille N dont les donnees sont comprise entre Vmin et Vmax.
    /*!
        \brief Attention, le pas entre les valeurs "(Vmax-Vmin)/(N-1)" doit etre compatible avec le type T.
        \param N La taille du vecteur.
        \param Vmin La valeur minimale.
        \param Vmax La taille maximale.
    */
    template <typename T>
    CArray1D<T> LinSpace(size_t N, const T& Vmin, const T& Vmax){
                BB_ASSERT(N>0);
                CArray1D<T> Vec(N);
                size_t N1=N-1;
                T step=(Vmax-Vmin)/T(N1);
                Vec[0]=Vmin;
                for(size_t p=1; p<N1; p++)
                    Vec[p]=Vec[p-1]+step;
                Vec[N1]=Vmax; //Pour eviter les erreurs de calculs...
                return Vec;};

    //!Fonction pour generer un vecteur dont les donnees sont comprise entre Vmin et Vmax et dont la taille est (Vmax-Vmin+1).
    /*!
        \param Vmin La valeur minimale.
        \param Vmax La taille maximale.
    */
    template <typename T>
    CArray1D<T> LinSpace(const T& Vmin, const T& Vmax){
                size_t N=size_t(Vmax-Vmin)+1;
                return LinSpace(N,Vmin,Vmax);};

    //!Fonction pour generer un vecteur dont les donnees sont comprise entre Vmin et Vmax avec un pas de step.
    /*!
        \param Vmin La valeur minimale.
        \param Vmax La taille maximale.
        \param step Le pas entre les valeurs.
    */
    template <typename T>
    CArray1D<T> LinSpaceStep(const T& Vmin, const T& Vmax, const T& step){
                size_t N=size_t(double(Vmax-Vmin)/double(step))+1;
                CArray1D<T> Vec(N);
                Vec[0]=Vmin;
                for(size_t p=1; p<N; p++)
                    Vec[p]=Vec[p-1]+step;
                return Vec;};

    //!Fonction pour creer une grille en X et Y suivant deux vecteurs x et y.
    /*!
        \param x Le vecteur suivant X.
        \param y Le vecteur suivant Y.
        \param X La grille suivant X.
        \param Y La grille suivant Y.
    */
    template <typename T>
    void MeshGrid(const CArray1D<T>& x, const CArray1D<T>& y,
                  CMatrix<T>& X, CMatrix<T>& Y){
                  CSize2D sizeout(y.GetSize(),x.GetSize());
                  X.Allocation(sizeout); Y.Allocation(sizeout);
                  for(size_t r=0; r<sizeout[0]; r++)
                        X.SetRow(r,x);
                  for(size_t c=0; c<sizeout[1]; c++)
                        Y.SetCol(c,y);
                  };

};

#endif //GRIDFUNCTION_H
