#ifndef _BSDF_H_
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
#define _BSDF_H_

//-----------------------------------------------
#include "Math.hpp"     //- Vec3f and Frame3f
#include "Fresnel.hpp"  //- Fresnel::Conductor(...) and Fresnel::Dielectric(...)
//-----------------------------------------------

/**
 * @brief Bidirectional Scattering Distribution Interface
 * 
 * Because all computations are done in tangent space,
 * This interface requires \f$ \omega_i \f$ to be in local tangent space.
 * You can use the Frame3f to compute a tangent orthonormal basis before calling these members functions.
 */
class BSDF
{   
    public:       
        /**
         * @brief BSDF sampling method
         * 
         * For delta distribution returns bsdf()/pdf()
         * Otherwise returns (f()cos(theta))/pdf() 
         * 
         * And write the sampled direction in out parameter
         * 
         * @param samples       IN: Generated samples in \f$ [0;1]^2 \f$
         * @param wi            IN: Incoming direction \f$ \omega_i \f$
         * @param out           OUT: Output direction \f$ \omega_o \f$
         * @return Spectrum     f()/pdf() for delta distributions, (f()cos(theta))/pdf() otherwise
         */
        virtual Spectrum sample(const Vec2f & samples, const Vec3f & wi, Vec3f & out) const = 0;
};

#endif/*_BSDF_H_*/