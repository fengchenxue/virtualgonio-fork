#if !defined(MMORPHOLOGY_H)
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
#define MMORPHOLOGY_H

#pragma once

#include <math.h>

#include "../../Containers/Array1D.h"
#include "../../Geometry/PointND.h"
#include "../../Math/Matrix.h"

namespace MMorpho
{
    //Un element structurant bianaire
    class CEBin2D : public CArray1D<CPoint2Di>
    {
    protected:
        void InitLine(CArray1Di& X, CArray1Di&Y, int x1, int y1, int x2, int y2);

    public:
        CEBin2D() : CArray1D<CPoint2Di>() {
            };

        bool Create(const CArray2Db& es);

        bool Square(int row, int col);

        bool Line(int size, int deg);

        bool Disk(int radius);
    };

    //Les fonctions de la morphologie mathematique

    CMatrixb Dilation(CMatrixb& m, CEBin2D& e);

    CMatrixb Erosion(CMatrixb& m, CEBin2D& e);

    CMatrixb Opening(CMatrixb& m, CEBin2D& e);

    CMatrixb Closing(CMatrixb& m, CEBin2D& e);

};

#endif //MMORPHOLOGY_H
