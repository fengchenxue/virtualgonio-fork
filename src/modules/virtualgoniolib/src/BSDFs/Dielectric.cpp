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

Dielectric::Dielectric(const scalar & ior_interior, const scalar & ior_exterior)
{
    this->m_eta = ior_interior / ior_exterior;
    this->m_inv_eta = 1.f / this->m_eta;
}

Spectrum Dielectric::sample(const Vec2f & samples, const Vec3f & wi, Vec3f & out) const
{
    scalar cos_theta_t;
    scalar fresnel = Fresnel::Dielectric(Frame3f::cos_theta(wi), m_eta, cos_theta_t);
    if(samples.x < fresnel) /* reflection */
    {
        /* computing the reflected ray */
        out = Frame3f::reflect(wi);
        /* float pdf = fresnel; */
        return( Spectrum(1.f) );
    }
    else /* transmission */ 
    {
        /* computing the refracted ray */
        scalar eta_scale = - ((cos_theta_t < 0.f) ? this->m_inv_eta : this->m_eta );
        out = Vec3f(eta_scale*wi.x,eta_scale*wi.y,cos_theta_t);
        /* float pdf = 1.f-fresnel; */
        return( Spectrum(1.f) );
        /* Solid Angle Compression ? */
        //scalar factor = -eta_scale;
        //return( Spectrum(factor * factor) );
    }
}
