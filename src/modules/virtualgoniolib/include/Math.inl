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

//------------------------------------------------------------------------------------------------------------
//-- VEC2 Constructors
//------------------------------------------------------------------------------------------------------------
template<typename T>
vec2_t<T>::vec2_t()
    :x(static_cast<T>(0)), y(static_cast<T>(0))
{;}

template<typename T>
vec2_t<T>::vec2_t(T scalar)
    :x(scalar), y(scalar)
{;}

template<typename T>
vec2_t<T>::vec2_t(T _x, T _y)
    :x(_x), y(_y)
{;}

template<typename T>
template<typename U>
vec2_t<T>::vec2_t(const vec2_t<U> & v)
    :x(static_cast<T>(v.x)), y(static_cast<T>(v.y))
{;}

template<typename T>
template<typename U>
vec2_t<T>::vec2_t(const vec3_t<U> & v)
    :x(static_cast<T>(v.x)), y(static_cast<T>(v.y))
{;}

//------------------------------------------------------------------------------------------------------------
//-- VEC2 Operators
//------------------------------------------------------------------------------------------------------------
template<typename T>
vec2_t<T>& vec2_t<T>::operator= (const vec2_t & v)
{
    this->x = v.x;
    this->y = v.y;
    return(*this);
}

template<typename T>
vec2_t<T>& vec2_t<T>::operator+=(const vec2_t & v)
{
    this->x += v.x;
    this->y += v.y;
    return(*this);
}

template<typename T>
vec2_t<T>& vec2_t<T>::operator-=(const vec2_t & v)
{
    this->x -= v.x;
    this->y -= v.y;
    return(*this);
}


template<typename T>
vec2_t<T>& vec2_t<T>::operator+=(const T & scalar)
{
    this->x += scalar;
    this->y += scalar;
    return(*this);
}

template<typename T>
vec2_t<T>& vec2_t<T>::operator-=(const T & scalar)
{
    this->x -= scalar;
    this->y -= scalar;
    return(*this);
}

template<typename T>
vec2_t<T>& vec2_t<T>::operator*=(const T & scalar)
{
    this->x *= scalar;
    this->y *= scalar;
    return(*this);
}

template<typename T>
vec2_t<T>& vec2_t<T>::operator/=(const T & scalar)
{
    this->x /= scalar;
    this->y /= scalar;
    return(*this);
}

//-- Unary
template<typename T> 
vec2_t<T> operator+(const vec2_t<T> & v)
{
    return(v);
}

template<typename T> 
vec2_t<T> operator-(const vec2_t<T> & v)
{
    return vec2_t<T>(-v.x,-v.y);
}
//-- Binary
template<typename T> 
vec2_t<T> operator+(const vec2_t<T> & v, const vec2_t<T> & w)
{
    return vec2_t<T>(v.x+w.x,v.y+w.y);
}

template<typename T> 
vec2_t<T> operator-(const vec2_t<T> & v, const vec2_t<T> & w)
{
    return vec2_t<T>(v.x-w.x,v.y-w.y);
}

template<typename T> 
vec2_t<T> operator+(const vec2_t<T> & v, const T & s)
{
    return vec2_t<T>(v.x+s,v.y+s);
}

template<typename T> 
vec2_t<T> operator-(const vec2_t<T> & v, const T & s)
{
    return vec2_t<T>(v.x-s,v.y-s);
}

template<typename T> 
vec2_t<T> operator*(const vec2_t<T> & v, const T & s)
{
    return vec2_t<T>(v.x*s,v.y*s);
}

template<typename T> 
vec2_t<T> operator/(const vec2_t<T> & v, const T & s)
{
    return vec2_t<T>(v.x/s,v.y/s);
}

template<typename T> 
vec2_t<T> operator+(const T & s, const vec2_t<T> & v)
{
    return vec2_t<T>(v.x+s,v.y+s);
}

template<typename T> 
vec2_t<T> operator-(const T & s, const vec2_t<T> & v)
{
    return vec2_t<T>(v.x-s,v.y-s);
}

template<typename T> 
vec2_t<T> operator*(const T & s, const vec2_t<T> & v)
{
    return vec2_t<T>(v.x*s,v.y*s);
}

template<typename T> 
vec2_t<T> operator/(const T & s, const vec2_t<T> & v)
{
    return vec2_t<T>(v.x/s,v.y/s);
}



//------------------------------------------------------------------------------------------------------------
//-- VEC3 Constructors
//------------------------------------------------------------------------------------------------------------
template<typename T>
vec3_t<T>::vec3_t()
    :x(static_cast<T>(0)), y(static_cast<T>(0)), z(static_cast<T>(0))
{;}

template<typename T>
vec3_t<T>::vec3_t(T scalar)
    :x(scalar), y(scalar), z(scalar)
{;}

template<typename T>
vec3_t<T>::vec3_t(T _x, T _y, T _z)
    :x(_x), y(_y), z(_z)
{;}

template<typename T>
template<typename U>
vec3_t<T>::vec3_t(const vec2_t<U> & v)
    :x(static_cast<T>(v.x)), y(static_cast<T>(v.y)), z(static_cast<T>(0))
{;}

template<typename T>
template<typename U>
vec3_t<T>::vec3_t(const vec3_t<U> & v)
    :x(static_cast<T>(v.x)), y(static_cast<T>(v.y)), z(static_cast<T>(v.z))
{;}

//------------------------------------------------------------------------------------------------------------
//-- VEC3 Operators
//------------------------------------------------------------------------------------------------------------
template<typename T>
vec3_t<T>& vec3_t<T>::operator= (const vec3_t & v)
{
    this->x = v.x;
    this->y = v.y;
    this->z = v.z;
    return(*this);
}

template<typename T>
vec3_t<T>& vec3_t<T>::operator+=(const vec3_t & v)
{
    this->x += v.x;
    this->y += v.y;
    this->z += v.z;
    return(*this);
}

template<typename T>
vec3_t<T>& vec3_t<T>::operator-=(const vec3_t & v)
{
    this->x -= v.x;
    this->y -= v.y;
    this->z -= v.z;
    return(*this);
}

template<typename T>
vec3_t<T>& vec3_t<T>::operator*=(const vec3_t & v)
{
    this->x *= v.x;
    this->y *= v.y;
    this->z *= v.z;
    return(*this);
}

template<typename T>
vec3_t<T>& vec3_t<T>::operator/=(const vec3_t & v)
{
    this->x /= v.x;
    this->y /= v.y;
    this->z /= v.z;
    return(*this);
}


template<typename T>
vec3_t<T>& vec3_t<T>::operator+=(const T & scalar)
{
    this->x += scalar;
    this->y += scalar;
    this->z += scalar;
    return(*this);
}

template<typename T>
vec3_t<T>& vec3_t<T>::operator-=(const T & scalar)
{
    this->x -= scalar;
    this->y -= scalar;
    this->z -= scalar;
    return(*this);
}

template<typename T>
vec3_t<T>& vec3_t<T>::operator*=(const T & scalar)
{
    this->x *= scalar;
    this->y *= scalar;
    this->z *= scalar;
    return(*this);
}

template<typename T>
vec3_t<T>& vec3_t<T>::operator/=(const T & scalar)
{
    this->x /= scalar;
    this->y /= scalar;
    this->z /= scalar;
    return(*this);
}

//-- Unary
template<typename T> 
vec3_t<T> operator+(const vec3_t<T> & v)
{
    return(v);
}

template<typename T> 
vec3_t<T> operator-(const vec3_t<T> & v)
{
    return vec3_t<T>(-v.x,-v.y,-v.z);
}
//-- Binary
template<typename T> 
vec3_t<T> operator+(const vec3_t<T> & v, const vec3_t<T> & w)
{
    return vec3_t<T>(v.x+w.x,v.y+w.y,v.z+w.z);
}

template<typename T> 
vec3_t<T> operator-(const vec3_t<T> & v, const vec3_t<T> & w)
{
    return vec3_t<T>(v.x-w.x,v.y-w.y,v.z-w.z);
}

template<typename T> 
vec3_t<T> operator+(const vec3_t<T> & v, const T & s)
{
    return vec3_t<T>(v.x+s,v.y+s,v.z+s);
}

template<typename T> 
vec3_t<T> operator-(const vec3_t<T> & v, const T & s)
{
    return vec3_t<T>(v.x-s,v.y-s,v.z-s);
}

template<typename T> 
vec3_t<T> operator*(const vec3_t<T> & v, const T & s)
{
    return vec3_t<T>(v.x*s,v.y*s,v.z*s);
}

template<typename T> 
vec3_t<T> operator/(const vec3_t<T> & v, const T & s)
{
    return vec3_t<T>(v.x/s,v.y/s,v.z/s);
}

template<typename T> 
vec3_t<T> operator+(const T & s, const vec3_t<T> & v)
{
    return vec3_t<T>(v.x+s,v.y+s,v.z+s);
}

template<typename T> 
vec3_t<T> operator-(const T & s, const vec3_t<T> & v)
{
    return vec3_t<T>(v.x-s,v.y-s,v.z-s);
}

template<typename T> 
vec3_t<T> operator*(const T & s, const vec3_t<T> & v)
{
    return vec3_t<T>(v.x*s,v.y*s,v.z*s);
}

template<typename T> 
vec3_t<T> operator/(const T & s, const vec3_t<T> & v)
{
    return vec3_t<T>(v.x/s,v.y/s,v.z/s);
}

template<typename T> 
bool operator==(const vec3_t<T> & v1, const vec3_t<T> & v2)
{
    return( (v1.x == v2.x) && (v1.y == v2.y) && (v1.z == v2.z) );
}