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

Lambertian::Lambertian(float refl)
    :m_rho( Spectrum::fromRGB(Vec3f(refl)) )
{;}

Lambertian::Lambertian(Vec3f refl_rgb)
    :m_rho( Spectrum::fromRGB(refl_rgb) )
{;}

/**
 * @brief Lambertian Diffuse BSDF sampling
 * 
 * Generating random direction on unit hemisphere proportional to cosine-weighted solid angle
 * Using a sampled vector \f$ u = (s_1,s_2)^t \f$ we compute \f$ \theta f$ and \f$ \phi f$ as follow: 
 * 
 * \f$ \phi = 2\pi s_1 \f$
 * \f$ \theta = \arccos(\sqrt{s_2}) \f$
 * 
 * We obtain the sampled direction : 
 * \f$ \sin(\theta) = \sqrt{1 - s_2} \f$
 * \f$ \cos(\theta) = \sqrt{s_2} \f$
 * \f$ \omega_o = ( \cos(\phi)\sin(\theta), \sin(\phi)\sin(\theta), \cos(\theta) ) \f$
 * 
 * We return `bsdf()/pdf()` multiplied by the cosine term
 * \f$ f(\omega_i, \omega_o) = \frac{\rho_d}{\pi} \f$
 * \f$ \text{pdf} : \frac{\cos(\theta)}{\pi} \f$
 * \f$ \frac{f(\omega_i, \omega_o)}{\text{pdf}} \cos(\theta) =  \frac{\pi\rho_d}{\pi\cos(\theta)}\cos(\theta) = \rho_d \f$
 * 
 * @param sample        IN: a vector containing 2 float samples in \f$ [0;1] \f$
 * @param wi            IN: the incident vector
 * @param wo            OUT: the output vector (sampled direction)
 * @return Spectrum     returns bsdf()\pdf() multiplied by cosine term
 */
Spectrum Lambertian::sample(const Vec2f & sample, const Vec3f & wi, Vec3f & wo) const
{
    if(Frame3f::cos_theta(wi) <= 0.f)
        return Spectrum(0.f);

    //-- Cosine weighted hemisphere sampling
    scalar phi = sample.y * m_2_pi;
    scalar sin_theta = std::sqrt(1.f - sample.x); 
    scalar cos_theta = std::sqrt(sample.x);
    wo = Vec3f(std::cos(phi) * sin_theta, std::sin(phi) * sin_theta, cos_theta);

    //-- f(\omega_i, \omega_o) = \frac{\rho}{\pi} 
    //-- p() = \frac{cos(\theta)}{\pi}
    //-- And we return (f(\omega_i,\omega_o) * cos(\theta)) divided by p()
    //-- Some terms are cancelling out
    return( m_rho );
}
