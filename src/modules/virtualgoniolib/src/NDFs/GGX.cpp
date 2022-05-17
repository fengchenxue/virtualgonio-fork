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

GGX::GGX(float alpha_x, float alpha_y)
    :m_alpha_x(alpha_x),m_alpha_y(alpha_y)
{;}

/**
 * @brief GGX lambda function
 *  
 * \Lambda(\omega) = \frac{ -1 + \sqrt{1+\alpha(\phi)^2\tan(\theta)^2} }{2}
 * with
 * \f$ \alpha(\phi) = \sqrt{ \cos(\phi)^2\alpha_x^2 + \sin(\phi)^2\alpha_y^2 } \f$
 * 
 * @param omega 
 * @return scalar 
 */
scalar GGX::lambda(const Vec3f & omega) const
{
    scalar alpha_phi = Frame3f::projected_roughness(omega,m_alpha_x,m_alpha_y);
    scalar nu = 1.f / (alpha_phi * fabs(Frame3f::tan_theta(omega)));
    scalar lambda = 0.5f * (-1.f + sqrt(1.f + 1.f / (nu*nu))); 
    return(lambda);
}


/**
 * @brief Slope distribution evaluation function
 * 
 * 
 */ 
scalar GGX::P22(scalar x, scalar y) const
{
    scalar x_sqr = x*x;
    scalar y_sqr = y*y;
    scalar sigma_x = m_alpha_x / std::sqrt(2.f);
    scalar sigma_y = m_alpha_y / std::sqrt(2.f);
    scalar sigma_x_sqr_2 = 2.f*sigma_x*sigma_x;
    scalar sigma_y_sqr_2 = 2.f*sigma_y*sigma_y;
    scalar denom = ( 1.f + (x_sqr/sigma_x_sqr_2) + (y_sqr/sigma_y_sqr_2) ); 
    scalar denom_sqr = denom*denom; 
    return( 1.f / ( ( m_2_pi * sigma_x * sigma_y) * (denom_sqr) ) );
}


/**
 * @brief Normal distribution evaluation function
 * 
 * This function must be statisfy :
 * \f$ \int_{\Omega_+}D(\omega_h) cos(\theta_h) d\omega_h = 1 \f$
 * 
 * \f$ D(\omega_h) = \frac{1}{\pi\alpha_x\alpha_y\cos(\theta_h)^4 \big(1+\tan(\theta_h)^2 ( \frac{\cos(\phi)^2}{\alpha_x^2} + \frac{\sin(\phi_h)^2}{\alpha_y^2} ) \big)^2 } \f$
 * 
 * @param wh        The microfacet normal (half-vector)
 * @return scalar    \f$  D(\omega_h) \f$   
 */
scalar GGX::D(const Vec3f & wh) const
{
    scalar cos_theta = Frame3f::cos_theta(wh);
    if(cos_theta <= 0.f)
        return(0.f);

    scalar tan_theta = Frame3f::tan_theta(wh);
    scalar cos_phi = Frame3f::cos_phi(wh);
    scalar sin_phi = Frame3f::sin_phi(wh);
    scalar tan_theta_sqr = tan_theta * tan_theta;
    scalar cos_theta_sqr = cos_theta * cos_theta;
    scalar exponent = ( cos_phi*cos_phi/(m_alpha_x*m_alpha_x) + sin_phi*sin_phi/(m_alpha_y*m_alpha_y) ) * tan_theta_sqr;
    scalar root = (1.f + exponent) * cos_theta_sqr;
    return(
                            1.f
    / //---------------------------------------------------            
        (m_pi * m_alpha_x * m_alpha_y * root * root)
    );
}

/**
 * @brief Smith's shadowing-masking term for a single direction
 * 
 * \f$ \text{G1}(\omega) = \frac{1}{1 + \Lambda(\omega)}  \f$
 * 
 * @param w         a direction vector
 * @param wh        the microfacet normal
 * @return scalar    \f$ G(\omega,\omega_h) \f$
 */
scalar GGX::G1(const Vec3f & w, const Vec3f & wh) const
{
    return( Real::min(1.f/(1.f+lambda(w)),1.f) );
}

/**
 * @brief Correlated Smith's shadowing-masking term
 * 
 * \f$ \text{GAF}(\omega) = \frac{1}{1 + \Lambda(\omega_o) + \Lambda(\omega_i)}  \f$
 * 
 * @param wi        the incident direction
 * @param wo        the outgoing direction
 * @param wh        the microfacet normal
 * @return scalar    \f$ G(\omega_i, \omega_o, \omega_h) \f$
 */
scalar GGX::GAFcorrelated(const Vec3f & wi, const Vec3f & wo, const Vec3f & wh) const
{
    return( Real::min(1.f/(1.f+lambda(wi)+lambda(wo)),1.f) );
}

/**
 * @brief Sample the GGX microfacet normal distribution
 * 
 * Using a sampled vector \f$ u = (s_1,s_2)^t \f$ 
 * and \f$ A(\phi) = \frac{\cos(\phi)^2}{\alpha_x^2} + \frac{\sin(\phi)^2}{\alpha_y^2} \f$ 
 * 
 * For isotropic GGX :
 * \f$ \phi = 2\pi \s_1  \f$
 * \f$ \theta = \arctan( \alpha \sqrt{\frac{s_2}{1-s_2}}) \f$
 * For anisotropic GGX :
 * \f$ \phi =  \f$
 * \f$ \theta = \arctan \big( \sqrt{\frac{s_2}{(1-s_2)A(\phi)}} \big) \f$
 * 
 * @param u         IN: an uniformly distributed 2D sample
 * @return Vec3f    the sampled normal
 */
Vec3f GGX::sample(float u1, float u2) const
{
    scalar theta = 0.f;
    scalar phi = 0.f;
    if(Real::equivf(m_alpha_x,m_alpha_y))
    {
        phi = m_2_pi * u1;
        theta = std::atan(m_alpha_x * std::sqrt(u2 / (1.f-u2) ));
    }
    else
    {
        phi = std::atan(m_alpha_y / m_alpha_x * std::tan(m_pi + 2.0f*m_pi*u1));
        phi += m_pi * std::floor( 2.0f*u1 + 0.5f );
        
        scalar cos_phi = std::cos(phi);
        scalar sin_phi = std::sin(phi);
        scalar cos_phi_over_alpha = cos_phi / m_alpha_x;
        scalar sin_phi_over_alpha = sin_phi / m_alpha_y;
        scalar alpha_phi = cos_phi_over_alpha*cos_phi_over_alpha + sin_phi_over_alpha*sin_phi_over_alpha;
        theta = std::atan( std::sqrt(u2 / ((1.0f-u2)*alpha_phi) ) );
    }
    return Conversion::polar_to_cartesian(theta,phi);
}
