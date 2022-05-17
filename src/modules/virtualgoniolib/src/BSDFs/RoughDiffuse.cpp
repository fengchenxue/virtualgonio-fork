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
#include "RoughBSDF.hpp"
#include <random>

RoughDiffuse::RoughDiffuse(MicrofacetDistribution * distrib, bool gaf, const Spectrum & refl, int samples)
    :RoughBSDF(distrib,gaf),m_reflectance(refl),m_samples(samples)
{;}

/**
 * Evaluates a rough diffuse model by using a cosine weighted sampling of the hemisphere.
 * 
 * First we recall the general microfacet equation :
 * \f$ f(\omega_i,\omega_o,\omega_g) = \int_{\Omega_+} \frac{|\omega_i \cdot \omega_m|}{|\omega_i \cdot \omega_g|}\frac{|\omega_o \cdot \omega_m|}{|\omega_o \cdot \omega_g|} f^{\mu}(\omega_i,\omega_o,\omega_m)D(\omega_m)G(\omega_i,\omega_o,\omega_m)d\omega_m \f$
 * 
 * Then, we recall that the diffuse bsdf is :
 * \f$ \frac{\rho_d}{\pi} \f$
 * We also use a cosine weighted hemisphere sampling method with the following pdf :
 * \f$ p(\omega)=\frac{\cos(\omega)}{\pi} \f$
 * We then evaluate the monte-carlo estimator :
 * 
 * \f$ f(\omega_i, \omega_o) = \frac{1}{N}\sum_{m=1}^{N} \frac{1}{p(\omega_{m})} \frac{|\omega_o \cdot \omega_m|}{\cos(\theta_o)} \frac{|\omega_i \cdot \omega_m|}{\cos(\theta_i)} \frac{\rho_d}{\pi} D(\omega_m)G(\omega_i,\omega_o,\omega_m) \f$ 
 * \f$ f(\omega_i, \omega_o) = \frac{\rho_d}{N}\sum_{m=1}^{N} \frac{1}{cos(\theta_{m})} \frac{|\omega_o \cdot \omega_m|}{\cos(\theta_o)} \frac{|\omega_i \cdot \omega_m|}{\cos(\theta_i)} D(\omega_m)G(\omega_i,\omega_o,\omega_m) \f$
 * Now, we evaluate \f$ f(\omega_i, \omega_o)\cos(\theta_o) \f$
 * \f$ f(\omega_i, \omega_o)\cos(\theta_o) = \frac{\rho_d}{N\cos(\theta_i)}\sum_{m=1}^{N} \frac{|\omega_o \cdot \omega_m||\omega_i \cdot \omega_m|}{cos(\theta_{m})}D(\omega_m)G(\omega_i,\omega_o,\omega_m) \f$
 */
Spectrum RoughDiffuse::evaluate(const Vec3f & wi, const Vec3f & wo, const Vec3f & wh) const
{
    /* Checking if well initialized */
    if(this->m_distribution == nullptr)
        return(Spectrum(-1.f));
    /* local persist pseudo random number generation variables */
    static std::default_random_engine re;
    static std::uniform_real_distribution<scalar> dis(0.f, 1.f);

    float N = static_cast<float>(m_samples);
    Spectrum rho_d = m_reflectance;
    scalar cos_theta_i = Frame3f::cos_theta(wi);
    /* Prevent zero division */
    if(Real::equivf(cos_theta_i,0.f))
        return Spectrum(0.f);

    Spectrum result(0.f);
    for(int s = 0; s < m_samples; s++)
    {
        /* Cosine Weighted Hemisphere Sampling */
        scalar u1 = dis(re);
        scalar u2 = dis(re);  
        scalar phi_m = m_2_pi * u1;
        scalar sin_theta_m = std::sqrt(1.f - u2); 
        scalar cos_theta_m = std::sqrt(u2);
        Vec3f wm( std::cos(phi_m) * sin_theta_m, std::sin(phi_m) * sin_theta_m, cos_theta_m);

        /* Evaluating the monte-carlo summation */
        scalar dotIM = dot_3f(wi,wm);
        scalar dotOM = dot_3f(wo,wm);
        if( (dotIM>0.f) && (dotOM>0.f) )
        {
            scalar D = m_distribution->D(wm);
            scalar G = (m_use_correlated_gaf) ? m_distribution->GAFcorrelated(wi,wo,wm) : m_distribution->G1(wo,wm) * m_distribution->G1(wi,wm);
            scalar val = (D * G * dotIM * dotOM) / cos_theta_m;
            result += Spectrum(val);
        }
    }
    return( result * (rho_d / (N*cos_theta_i)) );
}
