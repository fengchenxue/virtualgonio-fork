#ifndef _MATH_HPP_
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
#define _MATH_HPP_

#include <cmath>    //- std: sqrtf, expf, ...
#include <cstdint>  //- std: uint32_t, int32_t, ...
#include <cfloat>   //- FLT_MAX, DBL_MAX

//------------------------------------------------------------------------------------------------------------
//-- Constants
//------------------------------------------------------------------------------------------------------------
#ifndef USING_DOUBLE_PRECISION
    typedef float scalar;
    const scalar m_pi_6          = 0.523598775598f;  /* MathConstant: PI/6     (radians ->  30 degrees)  */
    const scalar m_pi_4          = 0.785398163397f;  /* MathConstant: PI/4     (radians ->  45 degrees)  */
    const scalar m_pi_3          = 1.047197551197f;  /* MathConstant: PI/3     (radians ->  60 degrees)  */
    const scalar m_pi_2          = 1.570796326795f;  /* MathConstant: PI/2     (radians ->  90 degrees)  */
    const scalar m_2_pi_3        = 2.094395102393f;  /* MathConstant: (2*PI)/3 (radians -> 120 degrees)  */
    const scalar m_3_pi_4        = 2.356194490192f;  /* MathConstant: (3*PI)/4 (radians -> 135 degrees)  */
    const scalar m_pi            = 3.141592653589f;  /* MathConstant: PI       (radians -> 180 degrees)  */
    const scalar m_5_pi_4        = 3.926990816987f;  /* MathConstant: (5*PI)/4 (radians -> 225 degrees)  */
    const scalar m_3_pi_2        = 4.712388980385f;  /* MathConstant: (3*PI)/2 (radians -> 270 degrees)  */
    const scalar m_7_pi_4        = 5.497787143782f;  /* MathConstant: (7*PI)/4 (radians -> 315 degrees)  */
    const scalar m_2_pi          = 6.283185307179f;  /* MathConstant: PI*2     (radians -> 360 degrees)  */
    const scalar m_i_pi          = 0.318309886184f;  /* MathConstant: 1/PI                               */
    const scalar m_sqrt_pi       = 1.77245385091f;   /* MathConstant: sqrt(PI)                           */
    const scalar m_sqrt_2        = 1.414213562373f;  /* MathConstant: sqrt(2)                            */
    const scalar m_i_sqrt_2      = 0.707106781187f;  /* MathConstant: 1/sqrt(2)                          */

    const scalar m_eps_3f        = 0.001f;
    const scalar m_eps_4f        = 0.0001f; 
    const scalar m_eps_5f        = 0.00001f;

    const scalar m_infinity      = FLT_MAX;
#else 
    typedef double scalar;
    const scalar m_pi_6        = 0.52359877559829887307710723054658;   /* MathConstant: PI/6     (radians ->  30 degrees)  */
    const scalar m_pi_4        = 0.78539816339744830961566084581988;   /* MathConstant: PI/4     (radians ->  45 degrees)  */
    const scalar m_pi_3        = 1.0471975511965977461542144610932;    /* MathConstant: PI/3     (radians ->  60 degrees)  */
    const scalar m_pi_2        = 1.5707963267948966192313216916398;    /* MathConstant: PI/2     (radians ->  90 degrees)  */
    const scalar m_2_pi_3      = 2.0943951023931954923084289221863;    /* MathConstant: (2*PI)/3 (radians -> 120 degrees)  */
    const scalar m_3_pi_4      = 2.3561944901923449288469825374596;    /* MathConstant: (3*PI)/4 (radians -> 135 degrees)  */
    const scalar m_pi          = 3.1415926535897932384626433832795;    /* MathConstant: PI       (radians -> 180 degrees)  */
    const scalar m_5_pi_4      = 3.9269908169872415480783042290994;    /* MathConstant: (5*PI)/4 (radians -> 225 degrees)  */
    const scalar m_3_pi_2      = 4.7123889803846898576939650749193;    /* MathConstant: (3*PI)/2 (radians -> 270 degrees)  */
    const scalar m_7_pi_4      = 5.4977871437821381673096259207391;    /* MathConstant: (7*PI)/4 (radians -> 315 degrees)  */
    const scalar m_2_pi        = 6.283185307179586476925286766559;     /* MathConstant: PI*2     (radians -> 360 degrees)  */    
    const scalar m_i_pi        = 0.318309886183790671537767526745;     /* MathConstant: 1/PI                               */
    const scalar m_sqrt_pi      = 1.7724538509055160272981674833411;   /* MathConstant: sqrt(PI)                           */
    const scalar m_sqrt_2      = 1.4142135623730950488016887242097;    /* MathConstant: sqrt(2)                            */
    const scalar m_i_sqrt_2    = 0.70710678118654752440084436210485;   /* MathConstant: 1/sqrt(2)                          */

    const scalar m_eps_3f       = 0.001;
    const scalar m_eps_4f       = 0.0001;
    const scalar m_eps_5f       = 0.00001;

    const scalar m_infinity     = DBL_MAX;
#endif

#define ToScalar(x) static_cast<scalar>(x)

//------------------------------------------------------------------------------------------------------------
//-- Util functions
//------------------------------------------------------------------------------------------------------------
namespace Real
{
    /**
     * @brief Check if two floats are equivalent
     * 
     * @param a         a floating number
     * @param b         a floating number
     * @param precision The precision of the equivalence
     * @return bool     return if a and b are equivalent (at epsilon) 
     */
    inline bool  equivf(scalar a, scalar b, scalar precision=m_eps_4f) {return(std::abs(a-b)<precision);}

    template<typename T, typename U> 
    inline T min(T a, U b) 
    {
        return (a<b)?a:static_cast<T>(b);
    }

    template<typename T, typename U> 
    inline T max(T a, U b) 
    {
        return (a>b)?a:static_cast<T>(b);
    }

    template<typename T> inline T max(T a, T b, T c)          {return max(a,max(b,c));}
    template<typename T> inline T min(T a, T b, T c)          {return min(a,min(b,c));}

    template<typename T, typename U, typename V> 
    inline T clamp(T x, U minV, V maxV)
    {
        return((x<minV)?static_cast<T>(minV):((x>maxV)?static_cast<T>(maxV):x));
    }    
}
//------------------------------------------------------------------------------------------------------------


//------------------------------------------------------------------------------------------------------------
//-- Gamma function approximation
//------------------------------------------------------------------------------------------------------------
static inline scalar abgam(scalar x)
{
    scalar factor[7];
    factor[0] = ToScalar(1./ 12.);
    factor[1] = ToScalar(1./ 30.);
    factor[2] = ToScalar(53./ 210.);
    factor[3] = ToScalar(195./ 371.);
    factor[4] = ToScalar(22999./ 22737.);
    factor[5] = ToScalar(29944523./ 19733142.);
    factor[6] = ToScalar(109535241009./ 48264275462.);
    scalar gamma = 0.5f*std::log(m_2_pi) - x + (x-0.5f)*std::log(x);
    gamma += factor[0]/(x+factor[1]/(x+factor[2]/(x+factor[3]/(x+factor[4]/(x+factor[5]/(x+factor[6]/x))))));
    return(gamma);
}

inline scalar gamma_function(scalar x)
{
    return(std::exp(abgam(x+5.f)) / (x*(x + 1)*(x + 2)*(x + 3)*(x + 4)) ); 
}
//------------------------------------------------------------------------------------------------------------


//------------------------------------------------------------------------------------------------------------
//-- Vectors
//------------------------------------------------------------------------------------------------------------
template<typename T> struct vec2_t;
template<typename T> struct vec3_t;
//------------------------------------------------------------------------------------------------------------
typedef vec2_t<int32_t> Vec2i;
typedef vec2_t<std::size_t> Vec2sz;
typedef vec2_t<scalar> Vec2f;
typedef vec3_t<scalar> Vec3f;
//------------------------------------------------------------------------------------------------------------
template<typename T>
struct vec2_t 
{
    union {
        struct { T x, y; };
        struct { T u, v; };
        struct { T s, t; };
        struct { T r, g; };
        T at[2];
    };

    vec2_t();
    vec2_t(T scalar);
    vec2_t(T _x, T _y);

    template <typename U>
    vec2_t(const vec2_t<U> & v);
    template <typename U>
    vec2_t(const vec3_t<U> & v);

    vec2_t& operator= (const vec2_t & v);
    vec2_t& operator+=(const vec2_t & v);
    vec2_t& operator-=(const vec2_t & v);

    vec2_t& operator+=(const T & scalar);
    vec2_t& operator-=(const T & scalar);
    vec2_t& operator*=(const T & scalar);
    vec2_t& operator/=(const T & scalar);

};
//-- Unary
template<typename T> vec2_t<T> operator+(const vec2_t<T> & v);
template<typename T> vec2_t<T> operator-(const vec2_t<T> & v);
//-- Binary
template<typename T> vec2_t<T> operator+(const vec2_t<T> & v, const vec2_t<T> & w);
template<typename T> vec2_t<T> operator-(const vec2_t<T> & v, const vec2_t<T> & w);
template<typename T> vec2_t<T> operator+(const vec2_t<T> & v, const T & s);
template<typename T> vec2_t<T> operator-(const vec2_t<T> & v, const T & s);
template<typename T> vec2_t<T> operator*(const vec2_t<T> & v, const T & s);
template<typename T> vec2_t<T> operator/(const vec2_t<T> & v, const T & s);
template<typename T> vec2_t<T> operator+(const T & s, const vec2_t<T> & v);
template<typename T> vec2_t<T> operator-(const T & s, const vec2_t<T> & v);
template<typename T> vec2_t<T> operator*(const T & s, const vec2_t<T> & v);
template<typename T> vec2_t<T> operator/(const T & s, const vec2_t<T> & v);

//------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------
template<typename T>
struct vec3_t 
{
    union {
        struct { T x, y, z; };
        struct { T u, v, w; };
        struct { T r, g, b; };
        T at[3];
    };

    vec3_t();
    vec3_t(T scalar);
    vec3_t(T _x, T _y, T _z);
    template <typename U> 
    vec3_t(const vec2_t<U> & v);
    template <typename U> 
    vec3_t(const vec3_t<U> & v);


    inline scalar norm_sqr()    const { return(x*x+y*y+z*z); }
    inline scalar length_sqr()  const { return this->norm_sqr(); }
    inline scalar norm()        const { return std::sqrt(norm_sqr()); }
    inline scalar length()      const { return this->norm(); }
    inline void   normalize()         { (*this)/=this->norm(); }
    
    inline scalar average()     const { return((x+y+z)/3.f); }

    vec3_t& operator= (const vec3_t & v);
    vec3_t& operator+=(const vec3_t & v);
    vec3_t& operator-=(const vec3_t & v);
    vec3_t& operator*=(const vec3_t & v);
    vec3_t& operator/=(const vec3_t & v);

    vec3_t& operator+=(const T & scalar);
    vec3_t& operator-=(const T & scalar);
    vec3_t& operator*=(const T & scalar);
    vec3_t& operator/=(const T & scalar);
};
//-- Unary
template<typename T> vec3_t<T> operator+(const vec3_t<T> & v);
template<typename T> vec3_t<T> operator-(const vec3_t<T> & v);
//-- Binary
template<typename T> vec3_t<T> operator+(const vec3_t<T> & v, const vec3_t<T> & w);
template<typename T> vec3_t<T> operator-(const vec3_t<T> & v, const vec3_t<T> & w);
template<typename T> vec3_t<T> operator+(const vec3_t<T> & v, const T & s);
template<typename T> vec3_t<T> operator-(const vec3_t<T> & v, const T & s);
template<typename T> vec3_t<T> operator*(const vec3_t<T> & v, const T & s);
template<typename T> vec3_t<T> operator/(const vec3_t<T> & v, const T & s);
template<typename T> vec3_t<T> operator+(const T & s, const vec3_t<T> & v);
template<typename T> vec3_t<T> operator-(const T & s, const vec3_t<T> & v);
template<typename T> vec3_t<T> operator*(const T & s, const vec3_t<T> & v);
template<typename T> vec3_t<T> operator/(const T & s, const vec3_t<T> & v);
//-- Equal
template<typename T> bool operator==(const vec3_t<T> & v, const vec3_t<T> & w);

//------------------------------------------------------------------------------------------------------------
inline Vec3f normalize_3f(const Vec3f & v)                  {return( v / v.norm() );}
inline Vec3f cross_3f(const Vec3f & v1, const Vec3f & v2)   {return Vec3f(v1.y*v2.z-v2.y*v1.z , v1.z*v2.x-v2.z*v1.x , v1.x*v2.y-v2.x*v1.y);}
inline scalar dot_3f(const Vec3f & v1, const Vec3f & v2)    {return (v1.x*v2.x+v1.y*v2.y+v1.z*v2.z);}
inline scalar dot(const Vec3f & v1, const Vec3f & v2)       {return (v1.x*v2.x+v1.y*v2.y+v1.z*v2.z);}
inline scalar average_3f(const Vec3f & v)                   {return dot_3f(v,Vec3f(0.3333333f));}
//------------------------------------------------------------------------------------------------------------


//------------------------------------------------------------------------------------------------------------
//---- Conversion -------------------------------------------------------------------------------------------- 
//- XYZ to RGB
//- Radians to Degrees
//- Cartesian coordinates to Polar coordinates
//------------------------------------------------------------------------------------------------------------
namespace Conversion
{
    /**
     * @brief Convert Polar coordinates to cartesian coordinates
     * 
     * @param theta     The zenithal angle
     * @param phi       The azimuthal angle
     * @return Vec3f    The cartesian vector
     */
    inline Vec3f polar_to_cartesian(scalar theta, scalar phi)
    {
        return Vec3f(std::cos(phi)*std::sin(theta), std::sin(phi)*std::sin(theta), std::cos(theta));
    }
    
    /**
     * @brief Convert Cartesian coordinates to Spherical coordinates
     * 
     * @param v         an arbitraty vector in cartesian coordinates
     * @return Vec3f    Spherical coordinates as (theta,phi,radius)
     */
    inline Vec3f cartesian_to_polar(const Vec3f & v)
    {
        scalar radius = v.length();
        scalar theta = std::acos(v.z / radius);
        scalar phi = std::atan2(v.y,v.x);
        return Vec3f(theta,phi,radius);
    }  

    /** Angle Conversion : Degrees -> Radians */
    inline scalar degree_to_radian(scalar angle) 
    {
        return angle*( m_pi/180.f);
    }    

    /**  Angle Conversion : Radians -> Degrees */
    inline scalar radian_to_degree(scalar angle) 
    {
        return angle*(180.f/m_pi );
    }  

    inline Vec3f XYZToRGB(const Vec3f xyz) 
    {
        return Vec3f(
            3.240479f * xyz.x - 1.537150f * xyz.y - 0.498535f * xyz.z,
            -0.969256f * xyz.x + 1.875991f * xyz.y + 0.041556f * xyz.z,
            0.055648f * xyz.x - 0.204043f * xyz.y + 1.057311f * xyz.z
        );
    }

    inline Vec3f RGBToXYZ(const Vec3f rgb) 
    {
        return Vec3f(
            0.412453f * rgb.x + 0.357580f * rgb.y + 0.180423f * rgb.z,
            0.212671f * rgb.x + 0.715160f * rgb.y + 0.072169f * rgb.z,
            0.019334f * rgb.x + 0.119193f * rgb.y + 0.950227f * rgb.z
        );
    }  
}
//------------------------------------------------------------------------------------------------------------


//------------------------------------------------------------------------------------------------------------
//-- Axis Aligned Bounding Box
//------------------------------------------------------------------------------------------------------------
struct AABB
{
    Vec3f lower_bound;
    Vec3f upper_bound;
    
    AABB()
        :lower_bound(+m_infinity),upper_bound(-m_infinity)
    {;}

    AABB(const AABB & box)
        :lower_bound(box.lower_bound), upper_bound(box.upper_bound)
    {;}

    ~AABB() {;}

    inline void expand(const Vec3f & v)
    {
        this->upper_bound.x = Real::max(v.x , this->upper_bound.x);
        this->upper_bound.y = Real::max(v.y , this->upper_bound.y);
        this->upper_bound.z = Real::max(v.z , this->upper_bound.z);
        this->lower_bound.x = Real::min(v.x , this->lower_bound.x); 
        this->lower_bound.y = Real::min(v.y , this->lower_bound.y); 
        this->lower_bound.z = Real::min(v.z , this->lower_bound.z); 
    }

    inline void expand(const AABB & b)
    {
        this->upper_bound.x = Real::max(b.upper_bound.x , this->upper_bound.x);
        this->upper_bound.y = Real::max(b.upper_bound.y , this->upper_bound.y);
        this->upper_bound.z = Real::max(b.upper_bound.z , this->upper_bound.z);
        this->lower_bound.x = Real::min(b.lower_bound.x , this->lower_bound.x); 
        this->lower_bound.y = Real::min(b.lower_bound.y , this->lower_bound.y); 
        this->lower_bound.z = Real::min(b.lower_bound.z , this->lower_bound.z); 
    }

    inline void add_margin(scalar margin=1.f)
    {
        Vec3f diagonal = this->upper_bound - this->lower_bound;
        diagonal.normalize();

        Vec3f offset_lower = -diagonal * margin;
        Vec3f offset_upper = +diagonal * margin;
        
        this->expand( this->lower_bound + offset_lower ); 
        this->expand( this->upper_bound + offset_upper ); 
    }

    inline Vec3f size() const {return(upper_bound - lower_bound);}
};
//------------------------------------------------------------------------------------------------------------
//-- Frame (based on Mitsuba and PBRT)
//------------------------------------------------------------------------------------------------------------
struct Frame3f
{
    Vec3f n, s, t; 

    Frame3f(const Vec3f & _s, const Vec3f & _t, const Vec3f & _n)
        :s(_s),t(_t),n(_n)
    {;}
    
    Frame3f(const Vec3f & _n)
        :n(_n)
    {
        Frame3f::coordinate_system(n,s,t);
    }

    inline Vec3f local_to_world(const Vec3f & v) const {return(s*v.x + t*v.y + n*v.z);} 
    inline Vec3f world_to_local(const Vec3f & v) const {return Vec3f( dot_3f(v,s), dot_3f(v,t), dot_3f(v,n) );} 

    //-- Tangent space
    static inline scalar cos_theta(const Vec3f& w)       {return w.z;}
    static inline scalar cos_2_theta(const Vec3f& w)     {return w.z*w.z;}
    static inline scalar sin_2_theta(const Vec3f& w)     {return Real::max(0.f, 1.f - cos_2_theta(w));}
    static inline scalar sin_theta(const Vec3f& w)       {return std::sqrt(sin_2_theta(w));}
    static inline scalar tan_theta(const Vec3f& w)       {return sin_theta(w) / cos_theta(w);}
    static inline scalar cos_phi(const Vec3f& w)         {return (sin_theta(w) == 0.f) ? ToScalar(1.f) : Real::clamp(w.x / sin_theta(w), -1.f, 1.f);}
    static inline scalar sin_phi(const Vec3f& w)         {return (sin_theta(w) == 0.f) ? ToScalar(0.f) : Real::clamp(w.y / sin_theta(w), -1.f, 1.f);}
    static inline scalar cos_2_phi(const Vec3f& w)       {return cos_phi(w) * cos_phi(w);}
    static inline scalar sin_2_phi(const Vec3f& w)       {return sin_phi(w) * sin_phi(w);} 
    
    static inline Vec3f reflect(const Vec3f& w)         {return Vec3f(-w.x,-w.y,+w.z);}
    /* return false if a total internal reflection is done */ 
    static inline bool refract(const Vec3f& wi, scalar eta, Vec3f & wo)
    {
        scalar cos_theta_i = Frame3f::cos_theta(wi);
        scalar sin_2_theta_i = Frame3f::sin_2_theta(wi);
        scalar sin_2_theta_t = eta * eta * sin_2_theta_i;
        if(sin_2_theta_t>=1.f) {return(false);}
        scalar cos_theta_t = sqrtf(Real::max(0.f,1.f - sin_2_theta_t));
        wo = Vec3f(-eta*wi.x, -eta*wi.y, -cos_theta_t);
        return(true);
    }

    static inline scalar projected_roughness(const Vec3f& v, const scalar alpha_x, const scalar alpha_y)
    {
        scalar cos_phi = Frame3f::cos_phi(v);
        scalar sin_phi = Frame3f::sin_phi(v);
		return std::sqrt(cos_phi*cos_phi*alpha_x*alpha_x + sin_phi*sin_phi*alpha_y*alpha_y);
    }

    static inline void coordinate_system(const Vec3f &a, Vec3f &b, Vec3f &c) 
    {
        if (std::abs(a.x) > std::abs(a.y)) 
        {
            scalar invLen = 1.0f / std::sqrt(a.x * a.x + a.z * a.z);
            c = Vec3f(a.z * invLen, 0.0f, -a.x * invLen);
        } 
        else 
        {
            scalar invLen = 1.0f / std::sqrt(a.y * a.y + a.z * a.z);
            c = Vec3f(0.0f, a.z * invLen, -a.y * invLen);
        }
        b = cross_3f(c, a);
    }

    // Return (radius,theta,phi)^t from (x,y,z)^t
    static inline Vec3f cartesian_to_spherical(const Vec3f & v) 
    {
        scalar radius = v.length();
        scalar theta = std::acos(v.z / radius);
        scalar phi = std::atan2(v.y,v.x);
        return Vec3f(radius,theta,phi);
    }
};



#include "Math.inl"


#ifdef MATH_PRINT
    #include <iostream>
    inline std::ostream& operator<<(std::ostream& os, const Vec2f& v)   {return(os<<"( "<<v.x<<" ; "<<v.y<<" )");}
    inline std::ostream& operator<<(std::ostream& os, const Vec3f& v)   {return(os<<"( "<<v.x<<" ; "<<v.y<<" ; "<<v.z<<" )");}
    inline std::ostream& operator<<(std::ostream& os, const AABB&  b)   {return(os<<b.lower_bound<<" - "<<b.upper_bound << " Size: " << b.size());}
#endif/*MATH_PRINT*/


#endif/*_MATH_HPP_*/