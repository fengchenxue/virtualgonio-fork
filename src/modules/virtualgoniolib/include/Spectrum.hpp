#ifndef _SPECTRUM_HPP_
/*
    This file contains code form pbrt-v3/src/core/spectrum.h file
    
    Modifications added :
    - Indentation have been changed.
    - Default constructors have been added.
    - Several operators have been added.
    - Inheritance added to RGBSpectrum in order to properly use the HemisphericalSensor.hpp lib.

    The original file follows the BSD 2-Clause "Simplified" License and must retain the following copyright notice :


    pbrt source code is Copyright(c) 1998-2016
                        Matt Pharr, Greg Humphreys, and Wenzel Jakob.

    This file is part of pbrt.

    Redistribution and use in source and binary forms, with or without
    modification, are permitted provided that the following conditions are
    met:

    - Redistributions of source code must retain the above copyright
      notice, this list of conditions and the following disclaimer.

    - Redistributions in binary form must reproduce the above copyright
      notice, this list of conditions and the following disclaimer in the
      documentation and/or other materials provided with the distribution.

    THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS
    IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED
    TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A
    PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
    HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
    SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
    LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
    DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
    THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
    (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
    OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

 */
#define _SPECTRUM_HPP_

//-- Math library
#include "Math.hpp" //- Real: clamp, lerp
//-- Hemispherical sensor library
#include "HemisphericalSensor.hpp" //- SensorDataInterface
//-- Tables used to load sampled spectrum data
#include "Spectrum_CIE_XYZ_tables.hpp" 
//- Tables      : CIE_lambda[], CIE_X[], CIE_Y[], CIE_Z[]
//- Constants   : nCIESamples, CIE_Y_integral
//- Utils       : FindInterval(), isSpectrumSamplesSorted(), SortSpectrumSamples(), InterpolateSpectrumSamples() 


//=======================================================================================  
//=== Coefficient Spectrum
//======================================================================================= 
template<int SpectralSamples>
class CoefficientSpectrum
{
    protected:
        scalar c[SpectralSamples];
    public:
        //-------------------------------------------
        //-- Constructors
        //-------------------------------------------
        CoefficientSpectrum()
        {
            for(int i=0; i<SpectralSamples; i++)
                this->c[i] = 0.f;
        }

        CoefficientSpectrum(scalar v)
        {
            for(int i=0; i<SpectralSamples; i++)
                this->c[i] = v;
        }

        CoefficientSpectrum(const CoefficientSpectrum & s)
        {
            for(int i=0; i<SpectralSamples; i++)
                this->c[i] = s.c[i];
        }

        //-------------------------------------------
        //-- Methods
        //-------------------------------------------
        CoefficientSpectrum Clamp(float low = 0.f, float high = m_infinity)
        {
            CoefficientSpectrum res;
            for(int i=0; i<SpectralSamples; i++)
                res.c[i] = Real::clamp(this->c[i],low,high);
            return(res);
        }

        friend CoefficientSpectrum Sqrt(const CoefficientSpectrum & s)
        {
            CoefficientSpectrum res;
            for(int i=0; i<SpectralSamples; i++)
                res.c[i] = std::sqrt(s.c[i]);
            return(res);
        }

        bool isZero() const
        {
            for(int i=0; i<SpectralSamples; i++)
                if(!Real::equivf(this->c[i],0.f))
                    return(false);
            return(true);
        }

        //-------------------------------------------
        //-- Operators with Spectrums : Assign operators
        //-------------------------------------------
        CoefficientSpectrum & operator=(const CoefficientSpectrum & s)
        {
            for(int i=0; i<SpectralSamples; i++)
                this->c[i] = s.c[i];
            return(*this);
        } 
        
        CoefficientSpectrum & operator+=(const CoefficientSpectrum & s)
        {
            for(int i=0; i<SpectralSamples; i++)
                this->c[i] += s.c[i];
            return(*this);
        } 

        CoefficientSpectrum & operator*=(const CoefficientSpectrum & s)
        {
            for(int i=0; i<SpectralSamples; i++)
                this->c[i] *= s.c[i];
            return(*this);
        } 

        //-------------------------------------------
        //-- Operators with Spectrums : Boolean operators
        //-------------------------------------------
        CoefficientSpectrum & operator==(const CoefficientSpectrum & s)
        {
            for(int i=0; i<SpectralSamples; i++)
                if(this->c[i] != s.c[i])
                    return(false);
            return(true);
        }

        CoefficientSpectrum & operator!=(const CoefficientSpectrum & s)
        {
            return( !(*this == s) );
        } 

        //-------------------------------------------
        //-- Operators with Spectrums : Unary operators
        //-------------------------------------------
        CoefficientSpectrum operator+() const
        {
            return(*this);
        } 

        CoefficientSpectrum operator-() const
        {
            CoefficientSpectrum res;
            for(int i=0; i<SpectralSamples; i++)
                res.c[i] = -this->c[i];
            return(res);
        } 

        //-------------------------------------------
        //-- Operators with Spectrums : Binary operators
        //-------------------------------------------
        CoefficientSpectrum operator+(const CoefficientSpectrum & s) const
        {
            CoefficientSpectrum res = (*this);
            for(int i=0; i<SpectralSamples; i++)
                res.c[i] += s.c[i];
            return(res);
        } 
        
        CoefficientSpectrum operator-(const CoefficientSpectrum & s) const
        {
            CoefficientSpectrum res = (*this);
            for(int i=0; i<SpectralSamples; i++)
                res.c[i] -= s.c[i];
            return(res);
        } 

        CoefficientSpectrum operator*(const CoefficientSpectrum & s) const
        {
            CoefficientSpectrum res = (*this);
            for(int i=0; i<SpectralSamples; i++)
                res.c[i] *= s.c[i];
            return(res);
        } 

        CoefficientSpectrum operator/(const CoefficientSpectrum & s) const
        {
            CoefficientSpectrum res = (*this);
            for(int i=0; i<SpectralSamples; i++)
                res.c[i] /= s.c[i];
            return(res);
        } 



        //-------------------------------------------
        //-- Operators with Spectrums : Access operators
        //-------------------------------------------
        scalar operator[](int i) const
        {
            assert(i>=0 && i<SpectralSamples);
            return(this->c[i]);
        }
        
        scalar& operator[](int i)
        {
            assert(i>=0 && i<SpectralSamples);
            return(this->c[i]);
        }


        //-------------------------------------------
        //-- Operations with Scalars : Assign and Binary operators
        //-------------------------------------------
        CoefficientSpectrum & operator*=(scalar s)
        {
            for(int i=0; i<SpectralSamples; i++)
                this->c[i] *= s;
            return(*this);
        } 

        CoefficientSpectrum & operator/=(scalar s)
        {
            for(int i=0; i<SpectralSamples; i++)
                this->c[i] /= s;
            return(*this);
        } 

        CoefficientSpectrum operator+(scalar s) const
        {
            CoefficientSpectrum res = (*this);
            for(int i=0; i<SpectralSamples; i++)
                res.c[i] += s;
            return(res);
        } 

        friend CoefficientSpectrum operator+(scalar a, const CoefficientSpectrum &s) 
        {
            return s + a;
        }

        CoefficientSpectrum operator-(scalar s) const
        {
            CoefficientSpectrum res = (*this);
            for(int i=0; i<SpectralSamples; i++)
                res.c[i] -= s;
            return(res);
        } 

        friend CoefficientSpectrum operator-(scalar a, const CoefficientSpectrum &s) 
        {
            return s - a;
        }

        CoefficientSpectrum operator*(scalar s) const
        {
            CoefficientSpectrum res = (*this);
            for(int i=0; i<SpectralSamples; i++)
                res.c[i] *= s;
            return(res);
        } 

        friend CoefficientSpectrum operator*(scalar a, const CoefficientSpectrum &s) 
        {
            return s * a;
        }

        CoefficientSpectrum operator/(scalar s) const
        {
            CoefficientSpectrum res = (*this);
            for(int i=0; i<SpectralSamples; i++)
                res.c[i] /= s;
            return(res);
        } 

        friend CoefficientSpectrum operator/(scalar a, const CoefficientSpectrum &s) 
        {
            return s / a;
        }
};

class RGBSpectrum : public CoefficientSpectrum<3>, public SensorDataInterface
{
    public: 
        //-------------------------------------------
        //-- Constructors
        //-------------------------------------------
        RGBSpectrum()
            :CoefficientSpectrum<3>()
        {;}

        RGBSpectrum(scalar v)
            :CoefficientSpectrum<3>(v)
        {;}

        RGBSpectrum(const CoefficientSpectrum<3> & v)
            :CoefficientSpectrum<3>(v)
        {;}


        //-------------------------------------------
        //-- Utils 
        //-------------------------------------------
        static RGBSpectrum fromRGB(const Vec3f & rgb)
        {
            RGBSpectrum s;
            s.c[0] = rgb.x;
            s.c[1] = rgb.y;
            s.c[2] = rgb.z;
            return(s);
        }

        Vec3f toRGB() const
        {
            return Vec3f(this->c[0],this->c[1],this->c[2]);
        }

        static RGBSpectrum fromXYZ(const Vec3f & xyz)
        {
            Vec3f rgb = Conversion::XYZToRGB(xyz);
            return( fromRGB(rgb) );
        }
    
        /**
         * @brief Create a RGBSpectrum from a sampled spectrum data
         */
        static RGBSpectrum fromSampled(const float *lambda, const float *v, int n) 
        {
            // Sort samples if unordered, use sorted for returned spectrum
            if (!SpectrumUtils::isSpectrumSamplesSorted(lambda, v, n)) {
                std::vector<float> slambda(&lambda[0], &lambda[n]);
                std::vector<float> sv(&v[0], &v[n]);
                SpectrumUtils::SortSpectrumSamples(&slambda[0], &sv[0], n);
                return fromSampled(&slambda[0], &sv[0], n);
            }
            Vec3f sample_xyz(0.f);
            for (int i = 0; i < nCIESamples; ++i) {
                float val = SpectrumUtils::InterpolateSpectrumSamples(lambda, v, n, CIE_lambda[i]);
                sample_xyz.x += val * CIE_X[i];
                sample_xyz.y += val * CIE_Y[i];
                sample_xyz.z += val * CIE_Z[i];
            }

            float scale = float(CIE_lambda[nCIESamples - 1] - CIE_lambda[0]) /
                        float(CIE_Y_integral * nCIESamples);
            sample_xyz *= scale;
            return fromXYZ(sample_xyz);
        }

        //-------------------------------------------
        //-- Sensor Data Interface
        //-------------------------------------------
        void serialize(std::ostream & ostr) const override
        {
            ostr.write((char*) &this->c[0], 3*sizeof(scalar));
        }

        void unserialize(std::istream & istr) override
        {
            istr.read((char*) &this->c[0], 3*sizeof(scalar));
        }

        void accumulate(SensorDataInterface * sdata)
        {
            RGBSpectrum * spectrum = dynamic_cast<RGBSpectrum*>(sdata);
            if(nullptr != spectrum)
                (*this) += (*spectrum);
        }

        void scale(float factor) override
        {
            (*this) *= factor;
        }
};

typedef RGBSpectrum Spectrum;

#endif/*_SPECTRUM_HPP_*/