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
#include "Microfacet.hpp"

StudentT::StudentT(float alpha_x, float alpha_y, float gamma)
    :m_alpha_x(alpha_x),m_alpha_y(alpha_y),m_gamma(gamma)
{_precomputations();}


void StudentT::_precomputations(void)
{
    /* clamping gamma values */
    m_gamma = Real::clamp(m_gamma,1.51f,50.0f);
    _gamma_minus_one = m_gamma - 1.0f;
    _sqrt_gamma_minus_one = std::sqrt(_gamma_minus_one);
    /* precomputing $F_{22}(\gamma)$ and $F_{23}(\gamma)$ */
    scalar g  = m_gamma;
    scalar g2 = g*g;
    scalar g3 = g*g*g;
    _F22 = (
            (14.402f - 27.145f*g + 20.574f*g2 - 2.745f*g3)
    / //------------------------------------------------------------------
            (-30.612f + 86.567f*g - 84.341f*g2 + 29.938f*g3)
    );
    _F23 = (
            (-129.404f + 324.987f*g - 299.305f*g2 + 93.268f*g3)
    / //------------------------------------------------------------------
            (-92.609f + 256.006f*g - 245.663f*g2 + 86.064f*g3)
    );
    /* precomputing $F_1$ and $F_2$ */
    _F1 = std::pow(_gamma_minus_one , m_gamma) / (2.0f*m_gamma-3.0f); 
    _F2 = gamma_function(m_gamma-0.5f) / (gamma_function(m_gamma)*m_sqrt_pi); 
}


/**
 * @brief STD lambda function
 *  
 * @param omega 
 * @return scalar 
 */
scalar StudentT::lambda(const Vec3f & omega) const
{
    scalar tan_theta = std::abs(Frame3f::tan_theta(omega));
    if(Real::equivf(tan_theta,0.0))
        return(0.0f);
    
    scalar alpha = Frame3f::projected_roughness(omega,m_alpha_x,m_alpha_y);
    scalar lambda = 0.0f;

    scalar root = alpha*tan_theta;
    scalar rootInv = 1.0f / root;
    scalar rootInv2 = rootInv*rootInv;
    scalar rootInv3 = rootInv2*rootInv;
    
    scalar F21 = (
            (1.066f*rootInv + 2.655f*rootInv2 + 4.892f*rootInv3)
    / //------------------------------------------------------------------
        (1.038f + 2.969f*rootInv + 4.305f*rootInv2 + 4.418f*rootInv3)
    );

    scalar F24 = (
            (6.537f + 6.074f*rootInv - 0.623f*rootInv2 + 5.223f*rootInv3)
    / //------------------------------------------------------------------
            (6.538f + 6.103f*rootInv - 3.218f*rootInv2 + 6.347f*rootInv3)
    );

    scalar S1 = root * std::pow(_gamma_minus_one+rootInv2,1.5f-m_gamma);
    scalar S2 = F21 * (_F22+_F23*F24);

    lambda = ((S1*_F1+S2*_sqrt_gamma_minus_one)*_F2) - 0.5f;

    return( Real::max(lambda,0.0f) );
}

/**
 * @brief Student-t slope distribution evaluation function
 */
scalar StudentT::P22(scalar x, scalar y) const
{
    scalar dothh = x*x + y*y + 1.f;
    Vec3f wh = (1.f / std::sqrt(dothh)) * Vec3f(-x,-y,1.f);
    
    scalar cos_theta = Frame3f::cos_theta(wh);
    if(cos_theta<=0.)
        return(0.);
    
    scalar cos_theta_sqr = cos_theta*cos_theta;
    return( D(wh) * cos_theta_sqr * cos_theta_sqr );
}


/**
 * @brief Student-t normal distribution evaluation function
 * 
 * @param wh        The microfacet normal (half-vector)
 * @return float    \f$  D(\omega_h) \f$   
 */
scalar StudentT::D(const Vec3f & wh) const
{
    scalar cos_theta = Frame3f::cos_theta(wh);
    if(cos_theta <= 0.f)
        return(0.f);
    scalar cos_theta_2 = cos_theta*cos_theta;
    scalar exponent = ((wh.x*wh.x)/(m_alpha_x*m_alpha_x) + (wh.y*wh.y)/(m_alpha_y*m_alpha_y)) / cos_theta_2;
    scalar root = (1.0f + exponent/_gamma_minus_one);
    return(
                                        1.0f
    / //--------------------------------------------------------------------------------------
        (m_pi * m_alpha_x * m_alpha_y * cos_theta_2 * cos_theta_2 * std::pow(root,m_gamma))
    );
}

/**
 * @brief Smith's shadowing-masking term for a single direction
 * 
 * @param w         a direction vector
 * @param wh        the microfacet normal
 * @return scalar    \f$ G(\omega,\omega_h) \f$
 */
scalar StudentT::G1(const Vec3f & w, const Vec3f & wh) const
{
    if(dot(w,wh) * Frame3f::cos_theta(w) <= 0.f)
        return(0.f);
    return Real::min(1.f/(1.f+lambda(w)),1.f);
}

/**
 * @brief Correlated Smith's shadowing-masking term
 * 
 * @param wi        the incident direction
 * @param wo        the outgoing direction
 * @param wh        the microfacet normal
 * @return scalar    \f$ G(\omega_i, \omega_o, \omega_h) \f$
 */
scalar StudentT::GAFcorrelated(const Vec3f & wi, const Vec3f & wo, const Vec3f & wh) const
{
    if(dot(wo,wh) * Frame3f::cos_theta(wo) <= 0.0f)
        return(0.f);
    if(dot(wi,wh) * Frame3f::cos_theta(wi) <= 0.0f)
        return(0.f);
    return Real::min(1.0f/(1.0f+lambda(wo)+lambda(wi)),1.0f);
}

/**
 * @brief Sample the microfacet normal distribution
 * 
 * @param u         an uniformly distributed 2D sample
 * @return Vec3f    the sampled normal
 */
Vec3f StudentT::sample(float u1, float u2) const
{
    scalar theta = 0.0f;
    scalar phi = 0.0f;
    scalar power = 1.0f/(1.0f-m_gamma);
    if(Real::equivf(m_alpha_x,m_alpha_y))
    {
        phi = m_2_pi * u1;
        scalar alpha_sqr = _gamma_minus_one*m_alpha_x*m_alpha_y;
        scalar tan_theta_sqr = alpha_sqr * (std::pow(1.0f-u2,power) - 1.0f);
        theta = std::atan(std::sqrt(tan_theta_sqr));
    }
    else
    {
        phi = std::atan(m_alpha_y / m_alpha_x * std::tan(m_pi + 2.0f*m_pi*u1));
        phi += m_pi * std::floor( 2.0f*u1 + 0.5f );
        
        scalar cos_phi = std::cos(phi);
        scalar sin_phi = std::sin(phi);
        scalar cos_phi_over_alpha = cos_phi / m_alpha_x;
        scalar sin_phi_over_alpha = sin_phi / m_alpha_y;
        scalar alpha_phi = _gamma_minus_one / (cos_phi_over_alpha*cos_phi_over_alpha + sin_phi_over_alpha*sin_phi_over_alpha);
        scalar tan_theta_sqr = alpha_phi * (std::pow(1.0f-u2,power) - 1.0f);
        theta = std::atan(std::sqrt(tan_theta_sqr));
    }
    return Conversion::polar_to_cartesian(theta,phi);
}