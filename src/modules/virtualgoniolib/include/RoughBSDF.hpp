#ifndef _ROUGH_BSDF_H_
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
#define _ROUGH_BSDF_H_

/* BSDF Interface */
#include "BSDF.hpp"
/* Microfacet distributions functions */
#include "Microfacet.hpp"

/**
 * @brief Rough BSDF interface
 * 
 * This interface is used as a reference analytic model.
 * Measures done with the virtual gonioreflectometer uses the sampling methods of smooth bsdfs.
 * When comparing we just need the evaluate function of a rough (in microfacet sense) bsdf.
 * 
 * We just implement the BSDF Interface and we define a STUB for the sample method which we do not need.
 * All rough bsdfs must override the pure virtual evaluation function.
 * 
 * The evaluation function correspond to the cosine-weighted bsdf \f$ f(\omega_i, \omega_o)\cos(\theta_o) \f$
 */
class RoughBSDF : public BSDF
{
    protected: 
        MicrofacetDistribution *m_distribution; /**< a non-owned pointer to a microfacet distribution */ 
        bool                    m_use_correlated_gaf;

    public:
        /**
         * @brief Construct a new RoughBSDF
         * 
         * @param distrib_ptr 
         * @param gaf           true: correlated gaf 
         */
        RoughBSDF(MicrofacetDistribution * distrib_ptr, bool gaf)
            :m_distribution(distrib_ptr), m_use_correlated_gaf(gaf)
        {;}

        virtual ~RoughBSDF()
        {;}

        /**
         * @brief STUB for sampling routine, you may override it later
         */
        Spectrum sample(const Vec2f & samples, const Vec3f & wi, Vec3f & out) const override
        {
            out = Vec3f(0.f);
            return(0.f);
        }

        /**
         * @brief Evaluate a cosine weighted rough microfacet bsdf \f$ f(\omega_i, \omega_o)\cos(\theta_o) \f$
         * 
         * if MicrofacetDistribution is nullptr returns (-1)
         * 
         * @param wi        the incoming direction
         * @param wo        the output direction  
         * @return Spectrum the computed radiance 
         */
        virtual Spectrum evaluate(const Vec3f & wi, const Vec3f & wo, const Vec3f & wh) const = 0;
};


//=======================================================================================
//=== RoughBSDFs Models (Conductor,Diffuse,Mirror)
//======================================================================================= 


/**
 * @brief RoughMirror BRDF
 * 
 * This class models a roughmirror by evaluating a Cook-Torrance model using Fresnel = 1.
 * 
 * \f$ f(\omega_i, \omega_o)\cos(\theta_o) =  \frac{D(\omega_h)G(\omega_i,\omega_o,\omega_h)}{4\cos(\theta_i)} \f$
 * where
 * \f$ \omega_h = \frac{\omega_o+\omega_i}{||\omega_o+\omega_i||} \f$
 */
class RoughMirror : public RoughBSDF
{
    public:
        RoughMirror(MicrofacetDistribution * distrib, bool gaf);
        ~RoughMirror(){;}
        Spectrum evaluate(const Vec3f & wi, const Vec3f & wo, const Vec3f & wh) const override;
};

/**
 * @brief RoughConductor BRDF
 * 
 * Evaluates a Cook-Torrance model using IORs from conductors and IOR from current exterior medium.
 * 
 * \f$ f(\omega_i, \omega_o)\cos(\theta_o) =  \frac{D(\omega_h)G(\omega_i,\omega_o,\omega_h)F(\omega_i,\omega_h)}{4\cos(\theta_i)} \f$
 * where
 * \f$ \omega_h = \frac{\omega_o+\omega_i}{||\omega_o+\omega_i||} \f$
 */
class RoughConductor : public RoughBSDF
{
    private:
        Spectrum m_etaI;    /**< Index of refraction of exterior medium (ex: air = 1.000277f) \f$ \eta_i \f$ */  
        Spectrum m_etaT;    /**< Index of refraction of conductor material (real part) \f$ \eta_t \f$ */  
        Spectrum m_K;       /**< Absorbtion coefficient (imaginary part) \f$ k \f$ */  

    public:
        RoughConductor(MicrofacetDistribution * distrib, bool gaf, const Spectrum & etaI, const Spectrum & etaT, const Spectrum & K);
        ~RoughConductor(){;}
        Spectrum evaluate(const Vec3f & wi, const Vec3f & wo, const Vec3f & wh) const override;
};

/**
 * @brief RoughDiffuse BRDF
 * 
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
class RoughDiffuse : public RoughBSDF
{
    private:
        Spectrum    m_reflectance;  /**< Diffuse reflectance \f$ K_d \f$ */
        int         m_samples;      /**< Number of samples used */
    public:
        RoughDiffuse(MicrofacetDistribution * distrib, bool gaf, const Spectrum & Kd, int samples = 256);
        ~RoughDiffuse(){;}
        Spectrum evaluate(const Vec3f & wi, const Vec3f & wo, const Vec3f & wh) const override;
};

/**
 * @brief RoughDielectric BSDF
 * 
 * Evaluates a rough dielectric model.
 * 
 * Here we evaluates two different parts :
 * - the reflective one : which is a cook-torrance model with the current equation
 * \f$ f_r(i,o,n) = \frac{ F(i,h_r)D(h_r)G(i,o,h_r) }{ 4 |i \cdot n| |o \cdot n| } \f$ 
 * - the refractive one : using the following equation
 * \f$ f_t(\omega_i,\omega_o,\omega_g) = \frac{|\omega_i \cdot h_t||\omega_o \cdot h_t|}{|\omega_i \cdot \omega_g||\omega_o \cdot \omega_g|} \frac{ \eta_o^2 (1 - F(\omega_i,h_t)) G(\omega_i,\omega_o,h_t) D(h_t)  }{ (\eta_i(\omega_i \cdot h_t) + \eta_o(\omega_o \cdot h_t))^2} \f$ 
 */
class RoughDielectric : public RoughBSDF
{
    private:
        scalar  m_eta;        /**< Ratio between the interior and exterior indices of refraction */
        scalar  m_inv_eta;    /**< Inverse of the up above ratio */
    public:
        RoughDielectric(MicrofacetDistribution * distrib, bool gaf, scalar eta);
        ~RoughDielectric(){;}
        Spectrum evaluate(const Vec3f & wi, const Vec3f & wo, const Vec3f & wh) const override;
        Spectrum evaluate_reflective_part(const Vec3f & wi, const Vec3f & wo, const Vec3f & wh) const;
        Spectrum evaluate_refractive_part(const Vec3f & wi, const Vec3f & wo, const Vec3f & wh) const;
};




#endif/*_ROUGH_BSDF_H_*/