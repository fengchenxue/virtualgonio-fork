#ifndef _FRESNEL_HPP_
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
#define _FRESNEL_HPP_

#include "Spectrum.hpp"

namespace Fresnel
{   
    /**
     * @brief Compute the fresnel coefficient.
     * 
     * Compute the fresnel coefficient at the surface interface between two dielectrics.
     * 
     * @param _cos_theta_i  Cosine of the angle between the incident direction and the surface normal 
     * @param eta           Ratio of the two indices of refraction
     * @param _cos_theta_t  (output) Cosine of the angle between the transmitted direction and the surface normal
     * @return float        The fresnel reflection coefficient
     */
    inline scalar Dielectric(scalar _cos_theta_i, scalar eta, scalar & _cos_theta_t)
    {
        if(Real::equivf(eta,1.f)) /* if same medium just traverse the interface */
        {
            _cos_theta_t = -_cos_theta_i;
            return(0.f);
        }

        scalar scale_eta = (_cos_theta_i > 0.f) ? (1.f/eta) : (eta);
        scalar sin_theta_i_sqr = Real::max(1.f - _cos_theta_i*_cos_theta_i, 0.f);
        scalar cos_theta_t_sqr = 1.f - sin_theta_i_sqr * (scale_eta*scale_eta);
        /* Handling total internal reflection */
        if(cos_theta_t_sqr <= 0.f)
        {
            _cos_theta_t = 0.f;
            return(1.f);
        }        

        scalar cos_theta_i = std::abs(_cos_theta_i);
        scalar cos_theta_t = std::sqrt(cos_theta_t_sqr);
        _cos_theta_t = (_cos_theta_i>0.f) ? (-cos_theta_t) : (+cos_theta_t);

        /* computing r_\parallel */
        scalar Rparl =   (cos_theta_i - (eta * cos_theta_t)) / (cos_theta_i + (eta * cos_theta_t));
        /* computing r_\perp */
        scalar Rperp =   ((eta * cos_theta_i) - cos_theta_t) / ((eta * cos_theta_i) + cos_theta_t);
        /* returning \frac{1}{2} ( r^{2}_{\parallel} + r^{2}_{\perp} ) */
        return( 0.5f * (Rparl*Rparl + Rperp*Rperp) );
    }

    /**
     * @brief Compute the fresnel coefficient.
     * 
     * Compute the fresnel coefficient at the surface interface between two dielectrics.
     * 
     * @param _cos_theta_i  Cosine of the angle between the incident direction and the surface normal 
     * @param eta           Ratio of the two indices of refraction
     * @return scalar       The fresnel reflection coefficient
     */
    inline scalar Dielectric(scalar cos_theta_i, scalar eta)
    {
        scalar _cos_theta_t;
        return Fresnel::Dielectric(cos_theta_i,eta,_cos_theta_t);
    }

    /**
     * @brief Compute the fresnel coefficient (Conductor).
     * 
     * Compute the fresnel coefficient at the surface interface between a dielectric and a conductor.
     * 
     * @param cos_theta_i   Cosine of the angle between the incident direction and the surface normal 
     * @param eta_i         Index of refraction of the dielectric
     * @param eta_t         Index of refraction of the conductor (real part)
     * @param k             Absorbtion coefficent of the conductor (imaginary part)
     * @return Spectrum     The fresnel reflection coefficient
     */
    inline Spectrum Conductor(scalar cos_theta_i, const Spectrum & eta_i, const Spectrum & eta_t, const Spectrum & k)
    {
        cos_theta_i = Real::clamp(cos_theta_i, -1.f, 1.f);
        Spectrum eta = eta_t / eta_i;
        Spectrum etak = k / eta_i;

        scalar cos_theta_i2 = cos_theta_i * cos_theta_i;
        scalar sin_theta_i2 = 1.f - cos_theta_i2;
        Spectrum eta2 = eta * eta;
        Spectrum etak2 = etak * etak;

        Spectrum t0 = eta2 - etak2 - sin_theta_i2;
        Spectrum a2plusb2 = Sqrt(t0 * t0 + 4 * eta2 * etak2);
        Spectrum t1 = a2plusb2 + cos_theta_i2;
        Spectrum a = Sqrt(0.5f * (a2plusb2 + t0));
        Spectrum t2 = 2.f * cos_theta_i * a;
        Spectrum Rs = (t1 - t2) / (t1 + t2);

        Spectrum t3 = cos_theta_i2 * a2plusb2 + sin_theta_i2 * sin_theta_i2;
        Spectrum t4 = t2 * sin_theta_i2;
        Spectrum Rp = Rs * (t3 - t4) / (t3 + t4);

        return( 0.5f * (Rp + Rs) );
    }
}

#endif/*_FRESNEL_HPP_*/
