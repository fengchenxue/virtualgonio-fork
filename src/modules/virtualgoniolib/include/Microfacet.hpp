#ifndef _MICROFACET_H_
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
#define _MICROFACET_H_

#include <iostream>
#include <vector>
#define MICROFACET_INTERNAL static

#include "Math.hpp"

/**
 * @brief Microfacet distribution interface
 */
class MicrofacetDistribution
{
    public:      
        virtual ~MicrofacetDistribution()
        {;}

        /**
         * @brief Normal distribution evaluation function
         * 
         * This function must be statisfy :
         * \f$ \int_{\Omega_+}D(\omega_h) cos(\theta_h) d\omega_h = 1 \f$
         * 
         * @param wh        The microfacet normal (half-vector)
         * @return float    \f$  D(\omega_h) \f$   
         */
        virtual scalar D(const Vec3f & wh) const = 0;

        /**
         * @brief Slope distribution function  
         */
        virtual scalar P22(scalar x, scalar y) const = 0;

        /**
         * @brief Smith's shadowing-masking term for a single direction
         * 
         * @param w         a direction vector
         * @param wh        the microfacet normal
         * @return scalar    \f$ G(\omega,\omega_h) \f$
         */
        virtual scalar G1(const Vec3f & w, const Vec3f & wh) const = 0;
        
        /**
         * @brief Correlated Smith's shadowing-masking term
         * 
         * @param wi        the incident direction
         * @param wo        the outgoing direction
         * @param wh        the microfacet normal
         * @return scalar    \f$ G(\omega_i, \omega_o, \omega_h) \f$
         */
        virtual scalar GAFcorrelated(const Vec3f & wi, const Vec3f & wo, const Vec3f & wh) const = 0;
               
        /**
         * @brief Sample the microfacet normal distribution
         * 
         * @param u1        an uniformly distributed sample
         * @param u2        an uniformly distributed sample
         * @return Vec3f    the sampled normal
         */
        virtual Vec3f sample(float u1, float u2) const = 0;
};




/**
 * @brief Beckmann Distribution 
 * From : (1963) The Scattering of Electromagnetic Waves from Rough Surfaces. 
 * By   : Beckmann, P., and A. Spizzichino. 1963.
 */
class Beckmann : public MicrofacetDistribution
{
    private:
        scalar m_alpha_x; /**< Roughness in the tangent x direction */
        scalar m_alpha_y; /**< Roughness in the tangent y direction */

    public:
        Beckmann(float alpha_x, float alpha_y);
        ~Beckmann() {;}

        /**
         * @brief Evaluate the beckmann p22
         * 
         * The Beckmann slope distribution is a normalized normal distribution using the RMS roughness.
         * \f$ \alpha \f$ and \f$ \sigma \f$ are related by \f$ \sigma = \frac{\alpha}{\sqrt{2}} \f$  
         * 
         * \f$ P_{22}(\tilde{x_h},\tilde{y_h};\sigma_x,\sigma_y) = \frac{1}{2\pi\sigma_x\sigma_y} \exp(-\frac{1}{2} (\frac{x^2}{\sigma_x^2} + \frac{y^2}{\sigma_y^2})) \f$
         * 
         * properties: 
         * \int_{\mathbb{R}^2} P_{22}(\tilde{w_h}) d\tilde{w_h} = 1
         * 
         * @param x         the x slope 
         * @param y         the y slope
         * @return scalar    the slope distribution value
         */
        scalar P22(scalar x, scalar y) const override;

        /**
         * @brief Beckmann lambda function
         * 
         * \f$ \Lambda(\omega) = \tan\theta\int^{\infty}_{\cot\theta}(\tilde{x_h} - \cot\theta) \Big( \int_{-\infty}^{+\infty} P_{22}(\tilde{x_h},\tilde{y_h})d\tilde{y_h} \Big) d\tilde{x_h} \f$
         * \f$ \Lambda(\omega) = \frac{\exp(-\nu^2)}{2\nu\sqrt{\pi}} - \frac{\text{erf}(\nu)}{2} \fs
         * \f$ \Lambda(\omega) \approx \begin{cases} \frac{1.0 - 1.259\nu+0.396\nu^2}{3.535\nu + 2.181\nu^2} & \text{if}~~\nu < 1.6 \\ 0 &\text{otherwise}\end{cases} \fs
         * \f$ \nu = \frac{1}{\tan\theta\sqrt{\cos(\phi)^2\alpha_x^2 + \sin(\phi)^2\alpha_y^2}} \f$
         * 
         * @param omega 
         * @return scalar 
         */
        scalar lambda(const Vec3f & omega) const;

        /**
         * @brief Normal distribution evaluation function
         * 
         * Using the slope distribution relation :
         * \f$ D(\omega_h) = P_{22}(\tilde{\omega_{h}}) sec^{4}(\theta_h) \f$ 
         * \f$ D(\omega_h) = \frac{ P_{22}(\tilde{\omega_{h}}) } { cos^4(\theta_h) } \f$ 
         * normals \f$ \omega_h \in \Omega_+ \f$ and slopes \f$ \tilde{\omega_h}  \in \mathbb{R}^2 \f$ are linked by the bijection :
         * \f$ \tilde{\omega_h} = ~(-tan(\theta_h)cos(\phi_h), -tan(\theta_h)sin(\phi_h) )^t = ( \tilde{x_h} , \tilde{y_h} )^t  \f$
         * whose inverse is:
         * \f$ \omega_h =\frac{1}{\sqrt{1+\tilde{x_h}^2+\tilde{y_h}^2}} ( -\tilde{x_h} , -\tilde{y_h}, 1 )^t  \f$
         * in tangent space :
         * \f$ \tilde{x_h} = -\cos(\phi)\tan(\theta) =  \frac{-\cos(\phi)\sin(\theta)}{\cos(\theta)} = \frac{-\omega_h.x}{\omega_h.z} \f$
         * \f$ \tilde{y_h} = -\sin(\phi)\tan(\theta) =  \frac{-\sin(\phi)\sin(\theta)}{\cos(\theta)} = \frac{-\omega_h.y}{\omega_h.z} \f$
         * 
         * properties :
         * \f$ \int_{\Omega_+}D(\omega_h) cos(\theta_h) d\omega_h = 1 \f$
         * 
         * @param wh        The microfacet normal (half-vector)
         * @return scalar    \f$  D(\omega_h) \f$   
         */
        scalar D(const Vec3f & wh) const override;

        /**
         * @brief Smith's shadowing-masking term for a single direction
         * 
         * \f$ \text{G1}(\omega) = \frac{1}{1 + \Lambda(\omega)}  \f$
         * 
         * @param w         a direction vector
         * @param wh        the microfacet normal
         * @return scalar    \f$ G(\omega,\omega_h) \f$
         */
        scalar G1(const Vec3f & w, const Vec3f & wh) const override;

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
        scalar GAFcorrelated(const Vec3f & wi, const Vec3f & wo, const Vec3f & wh) const override;

        /**
         * @brief Sample the Beckmann normal distribution
         * 
         * Using a sampled vector \f$ u = (s_1,s_2)^t \f$ 
         * 
         * For isotropic Beckmann :
         * \f$ \phi = 2\pi \s_1  \f$
         * \f$ \theta = \arctan(\sqrt{-\alpha^2 \ln(1-s_2)}) \f$
         * For anisotropic Beckmann :
         * \f$ \phi =  \phi = \arctan( \frac{\alpha_y}{\alpha_u} \tan(\pi + 2\pi s_1) \f$
         * \f$ \theta = \arctan( \frac{\ln(s_2)}{ \frac{\cos(\phi)^2}{\alpha_x^2} + \frac{\sin(\phi)^2}{\alpha_y^2} } ) \f$
         * 
         * @param u         IN: an uniformly distributed 2D sample
         * @return Vec3f    the sampled normal
         */
        Vec3f sample(float u1, float u2) const override;
};


/**
 * @brief GGX or Trowbridge-Reitz Distribution 
 * 
 * From : (1975) Average irregularity representation of a rough ray reflection.
 * By   : Trowbridge, S., and K. P. Reitz.
 * 
 * From : (2007) Microfacet models for refraction through rough surfaces. 
 * By   : Walter, B., S. Marschner, H. Li, and K. Torrance.
 */
class GGX : public MicrofacetDistribution
{
    private:
        scalar m_alpha_x; /**< Roughness in the tangent x direction */
        scalar m_alpha_y; /**< Roughness in the tangent y direction */
    public:
        GGX(float alpha_x, float alpha_y);
        ~GGX() {;}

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
        scalar lambda(const Vec3f & omega) const;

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
        scalar D(const Vec3f & wh) const override;

        /**
         * @brief Slope distribution function 
         */
        scalar P22(scalar x, scalar y) const override;

        /**
         * @brief Smith's shadowing-masking term for a single direction
         * 
         * \f$ \text{G1}(\omega) = \frac{1}{1 + \Lambda(\omega)}  \f$
         * 
         * @param w         a direction vector
         * @param wh        the microfacet normal
         * @return scalar    \f$ G(\omega,\omega_h) \f$
         */
        scalar G1(const Vec3f & w, const Vec3f & wh) const override;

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
        scalar GAFcorrelated(const Vec3f & wi, const Vec3f & wo, const Vec3f & wh) const override;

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
        Vec3f sample(float u1, float u2) const override;
};


/**
 * @brief Student-t normal distribution function
 * From : (2017) STD: Student’s t-Distribution of Slopes for Microfacet Based BSDFs
 * By   : M. Ribardière, B. Bringier, D. Meneveaux, L. Simonot
 */
class StudentT : public MicrofacetDistribution
{
    private:
        scalar m_alpha_x;   /**< Roughness in the tangent x direction */
        scalar m_alpha_y;   /**< Roughness in the tangent y direction */
        scalar m_gamma;     /**< gamma parameter in range [1.2; +inf], when set to 2.0 the ndf is equivalent to GGX, Tending to Beckmann when tending to +inf */
        //=== Precomputed attributes
        scalar _gamma_minus_one;        /**< \f$ \gamma - 1 \f$  */
        scalar _sqrt_gamma_minus_one;   /**< \f$ \sqrt{\gamma - 1} \f$  */
        scalar _F22, _F23;              /**< \f$F_{22}\f$ and \f$F_{23}\f$ in the paper (GAF approximation) */          
        scalar _F1, _F2;

    public:
        StudentT(float alpha_x, float alpha_y, float gamma);
        ~StudentT() {;}

        scalar lambda(const Vec3f & omega) const;
        scalar P22(scalar x, scalar y) const override;
        scalar D(const Vec3f & wh) const override;
        scalar G1(const Vec3f & w, const Vec3f & wh) const override;
        scalar GAFcorrelated(const Vec3f & wi, const Vec3f & wo, const Vec3f & wh) const override;
        Vec3f sample(float u1, float u2) const override;

    private:
        void  _precomputations(void);
};




struct ThetaSector
{
    scalar a;                   /**< linear function coefficient */
    scalar b;                   /**< linear function coefficient */
    scalar factor_cdf_theta;    /**< precomputed factor for theta sampling  */
    scalar A_GAF;               /**< precomputed factor for the GAF computation */
};

/**
 * @brief Piecewise linear Normal Distribution Function
 * From : (2019) Microfacet BSDFs Generated from NDFs and Explicit Microgeometry
 * By   : M. Ribardière, B. Bringier, L. Simonot, D. Meneveaux
 */
class PiecewiseLinearNDF : public MicrofacetDistribution
{
    private:
        std::vector<ThetaSector> m_dx;  /**< Roughness in the tangent x direction */
        std::vector<ThetaSector> m_dy;  /**< Roughness in the tangent y direction */
        scalar m_dx0, m_dy0;            /**< Initial values */
        scalar m_normalization;         /**< Normalization factor */
        scalar m_delta_theta;           /**< Delta between two theta */ 

    public:
        PiecewiseLinearNDF(const std::vector<float> &X, const std::vector<float> &Y);
        ~PiecewiseLinearNDF() {;}

        scalar P22(scalar x, scalar y) const override;
        scalar D(const scalar & theta, const scalar & phi) const;

        scalar D(const Vec3f & wh) const override;
        scalar G1(const Vec3f & w, const Vec3f & wh) const override;
        scalar GAFcorrelated(const Vec3f & wi, const Vec3f & wo, const Vec3f & wh) const override;
        Vec3f sample(float u1, float u2) const override;

    private:
        scalar dx(size_t index, scalar theta) const;
        scalar dy(size_t index, scalar theta) const;
        void createLinearFunctions(std::vector<ThetaSector> & axis, const std::vector<float> & values);
        void normalization(void);
        scalar samplePhi(float sample) const;
        scalar sampleTheta(float sample, scalar phi) const;
        scalar CFunc(const scalar &thetaO, const scalar &tanThetaO, const scalar &thetaM) const;
        scalar part1(const scalar &C, const scalar &theta, const scalar & cos2phiO) const;
        scalar part2(const scalar &C, const scalar &theta, const scalar & cos2phiO) const;
        scalar lambda(
            const scalar &angle, 
            const int &k1, 
            const scalar &thetaK1, 
            const scalar &thetaO,
            const scalar &sinThetaO, 
            const scalar &cosThetaO,
            const scalar &cos2phiO
        ) const;
};

#endif/*_MICROFACET_H_*/