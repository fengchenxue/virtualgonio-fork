#if !defined(GRADINT2D_H)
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
#define GRADINT2D_H



#include "../Matrix.h"
#include "../../SignalProcessing/Frequency/FFT2D.h"
#include "../../SignalProcessing/Frequency/DCT2D.h"
#include "../Grid.h"

namespace GradInt2D
{

    //!Integration des gradients suivant la methode de HORN
    /*!
        \param surf La surface. Il est possible de donner une estimation de la surface en entree.
        \param gx Les gradients suivant X.
        \param gy Les gradients suivant Y.
        \param mask Le masque pour le calcul de la surface (peut etre a 0).
        \param iter Le nombre d'iteration pour l'integration.
    */
    //template <typename T>
    void Horn(CMatrix<double>& surf, CMatrix<double> gx, CMatrix<double> gy, CMatrix<double>& mask, size_t iter);

    //!Integration des gradients suivant la methode de FRANKOT et CHELLAPPA
    /*!
        \param surf La surface.
        \param gx Les gradients suivant X.
        \param gy Les gradients suivant Y.
    */
    //template <typename T>
    void FrankotChellappa(CMatrix<double>& surf, const CMatrix<double>& gx, const CMatrix<double>& gy);

    //!Integration des gradients suivant la methode de SIMCHONY et CHELLAPPA
    /*!
        \param surf La surface.
        \param gx Les gradients suivant X.
        \param gy Les gradients suivant Y.
    */
    void SimchonyChellappa(CMatrix<double>& surf, const CMatrix<double>& gx, const CMatrix<double>& gy);
};

#endif //GRADINT2D_H
