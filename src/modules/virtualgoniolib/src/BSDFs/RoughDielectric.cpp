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

RoughDielectric::RoughDielectric(MicrofacetDistribution * distrib, bool gaf, scalar eta)
    :RoughBSDF(distrib,gaf),m_eta(eta),m_inv_eta(1.f/eta)
{;}

Spectrum RoughDielectric::evaluate_reflective_part(const Vec3f & wi, const Vec3f & wo, const Vec3f & wh) const
{   
    /* Half-vector must points into the same hemisphere of the macrosurface normal */
    Vec3f h = wh * std::copysign(1.f,Frame3f::cos_theta(wh));
    scalar D = m_distribution->D(h);
    scalar G = (m_use_correlated_gaf) ? m_distribution->GAFcorrelated(wi,wo,h) : m_distribution->G1(wo,h) * m_distribution->G1(wi,h);
    scalar F = Fresnel::Dielectric(dot_3f(wi,h),m_eta);
    return( Spectrum(D*G*F)  / (4.f * fabs( Frame3f::cos_theta(wi) )) );
}

Spectrum RoughDielectric::evaluate_refractive_part(const Vec3f & wi, const Vec3f & wo, const Vec3f & wh) const
{
    scalar eta = (Frame3f::cos_theta(wi) > 0.f) ? m_eta : m_inv_eta;
    /* Compute the refraction half-vector */
    Vec3f h = normalize_3f(wi + eta*wo);
    /* Half-vector must points into the same hemisphere of the macrosurface normal */
    h *= std::copysign(1.f,Frame3f::cos_theta(h));
    
    scalar D = m_distribution->D(h);
    if(Real::equivf(D,0.f)){return( Spectrum(0.f) );}
    scalar G = (m_use_correlated_gaf) ? m_distribution->GAFcorrelated(wi,wo,h) : m_distribution->G1(wo,h) * m_distribution->G1(wi,h);
    if(Real::equivf(G,0.f)){return( Spectrum(0.f) );}

    scalar dotIH = dot_3f(wi,h);
    scalar dotOH = dot_3f(wo,h);
    if( (dotIH*wi.z)  <= 0.f || (dotOH*wo.z) <= 0.f) {return( Spectrum(0.f) );}

    scalar F = Fresnel::Dielectric(dotIH,m_eta);

    scalar sqrt_denom = dotIH + eta * dotOH; 
    scalar amount = (
            (D * G * (1.f-F) * eta * eta * dotIH * dotOH )
        / //------------------------------------------------------- 
            (Frame3f::cos_theta(wi) * sqrt_denom * sqrt_denom)
    );
    /* solid angle compression */
    //return Spectrum( fabsf(amount * (1.f/eta) * (1.f/eta)) );
    /* without solid angle compression */
     return Spectrum( fabsf(amount) );
}

Spectrum RoughDielectric::evaluate(const Vec3f & wi, const Vec3f & wo, const Vec3f & wh) const
{
	if(Frame3f::cos_theta(wi) == 0)
		return(Spectrum(0.f));

    if(this->m_distribution == nullptr)
        return(Spectrum(-1.f));

    /* Determine the type of interaction */
    bool reflect = Frame3f::cos_theta(wi)
        * Frame3f::cos_theta(wo) > 0;

    if(reflect)
        return evaluate_reflective_part(wi,wo,wh);
    else
        return evaluate_refractive_part(wi,wo,wh);
}
