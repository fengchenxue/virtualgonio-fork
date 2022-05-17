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
#include "SmoothBSDF.hpp"

Conductor::Conductor(const Spectrum & ior_exterior, const Spectrum & ior_interior, const Spectrum & K)
    :m_etaI(ior_exterior),m_etaT(ior_interior),m_K(K)
{;}

Spectrum Conductor::sample(const Vec2f & samples, const Vec3f & wi, Vec3f & out) const
{
    if(Frame3f::cos_theta(wi) <= 0.f)
      return Spectrum(0.f);

    out = Frame3f::reflect(wi);
    return Fresnel::Conductor(Frame3f::cos_theta(wi),this->m_etaI,this->m_etaT,this->m_K); 
}