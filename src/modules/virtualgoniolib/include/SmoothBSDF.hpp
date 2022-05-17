#ifndef _SMOOTH_BSDF_H_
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
#define _SMOOTH_BSDF_H_

/* BSDF Interface */
#include "BSDF.hpp"

/**
 * @brief Models a perfect diffuse material
 */
class Lambertian : public BSDF
{
    private:
        Spectrum m_rho; /**< \f$ K_d \f$ */  
    public:
        /**
         * @brief Construct a new Lambertian object with grayscale diffuse reflectance
         * 
         * @param refl grayscale diffuse reflectance 
         */
        Lambertian(float refl);

        /**
         * @brief Construct a new Lambertian object with RGB diffuse reflectance
         * 
         * @param refl_rgb RGB diffuse reflectance
         */
        Lambertian(Vec3f refl_rgb);
        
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
         * @param wi            IN: the incident vector \f$ \omega_i \f$
         * @param wo            OUT: the output vector (sampled direction) \f$ \omega_o \f$
         * @return Spectrum     returns bsdf()\pdf() multiplied by cosine term
         */
        Spectrum sample(const Vec2f & samples, const Vec3f & wi, Vec3f & out) const override;
};



/**
 * @brief Models a perfect specular material
 */
class Mirror : public BSDF
{
    public:
        Mirror();

        /**
         * @brief Sample a perfect mirror material
         * 
         * This sampling routine returns a perfect specular reflection.
         * 
         * @param samples   Generated samples 
         * @param wi        Incoming direction \f$ \omega_i \f$
         * @param out       (Reference) Output direction \f$ \omega_o \f$
         * @return Spectrum BSDF value 
         */
        Spectrum sample(const Vec2f & samples, const Vec3f & wi, Vec3f & out) const override;
};

/**
 * @brief Models a perfect conductor material
 */
class Conductor : public BSDF
{
    private:
        Spectrum m_etaI;    /**< Index of refraction of exterior medium (ex: air = 1.000277f) \f$ \eta_i \f$ */  
        Spectrum m_etaT;    /**< Index of refraction of conductor material (real part) \f$ \eta_t \f$ */  
        Spectrum m_K;       /**< Absorbtion coefficient (imaginary part) \f$ k \f$ */  
    public:
        /**
         * @brief Construct a new Conductor object
         * 
         * @param ior_exterior Index of refraction of exterior medium
         * @param ior_interior Index of refraction of conductor material
         * @param conductor_K Absorbtion coefficient
         */
        Conductor(const Spectrum & ior_exterior, const Spectrum & ior_interior, const Spectrum & conductor_K);

        /**
         * @brief Sample a smooth conductor BRDF
         * 
         * This sampling routine returns the following
         * <p><ul>
         * <li> \f$ \omega_o \f$ as a perfect reflection vector 
         * <li> the associated fresnel conductor reflectance
         * </ul><p>
         * 
         * @param samples   Generated samples 
         * @param wi        Incoming direction \f$ \omega_i \f$
         * @param out       (Reference) Output direction \f$ \omega_o \f$
         * @return Spectrum BSDF value 
         */
        Spectrum sample(const Vec2f & samples, const Vec3f & wi, Vec3f & out) const override;
};

/**
 * @brief Models a dielectric material
 */
class Dielectric : public BSDF
{
    private:
        scalar m_eta;        /**< Index of refraction of exterior medium (ex: air = 1.000277f) \f$ \eta_i \f$ */  
        scalar m_inv_eta;    /**< Inverse of the index */  
    public:
        /**
         * @brief Construct a new dielectric object
         * 
         * @param ior_exterior Index of refraction of exterior medium
         * @param ior_interior Index of refraction of interior material
         */
        Dielectric(const scalar & ior_interior, const scalar & ior_exterior);

        /**
         * @brief Sample a smooth conductor BRDF
         * 
         * This sampling routine returns the following
         * <p><ul>
         * <li> \f$ \omega_o \f$ as a perfect reflection vector 
         * <li> the associated fresnel conductor reflectance
         * </ul><p>
         * 
         * @param samples   Generated samples 
         * @param wi        Incoming direction \f$ \omega_i \f$
         * @param out       (Reference) Output direction \f$ \omega_o \f$
         * @return Spectrum BSDF value 
         */
        Spectrum sample(const Vec2f & samples, const Vec3f & wi, Vec3f & out) const override;
};



#endif/*_SMOOTH_BSDF_H_*/