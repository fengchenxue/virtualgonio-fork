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


//-- Constants ------------------------------------------
static const double S_PI   = 3.1415926535897932384626433832795;    /**< MATH_CONSTANT pi           \f$ \pi \f$             */
static const double S_PI_2 = 1.5707963267948966192313216916398;    /**< MATH_CONSTANT pi over two  \f$ \frac{\pi}{2} \f$   */         
static const double S_2_PI = 6.283185307179586476925286766559;     /**< MATH_CONSTANT two pi       \f$ 2\pi \f$            */
//-- Sensor Construction helpers ------------------------
static inline double degree_to_radian(double angle) {return angle*(S_PI/180.0);} /* Angle Conversion : Degrees -> Radians (DOUBLE)  */
static inline double radius(double theta)                                               { return( 2.0*sin( 0.5 * theta ) ); }
static inline double next_theta(double theta, size_t k, double factor)                  { return( theta+(2.0/sqrt(factor))*sin(0.5*theta)*sqrt( S_PI/double(k) ) ); }
static inline size_t next_k(double r0, double r1, size_t k0)                            { double r = r1/r0; return size_t( round(r*r*k0) ); }
static inline double next_theta_corrected(double cap, double th, size_t k0, size_t k1)  { double ct0 = cos(cap); double ct = cos(th); return( acos(ct-(1.0-ct0)*double(k1-k0)) ); }
struct TSSAnnulus
{
    size_t k;
    double theta;
    double radius;

    TSSAnnulus(size_t _k, double _th, double _r)
        :k(_k),theta(_th),radius(_r)
    {;}
};
//-------------------------------------------------------


//=======================================================================================
//=== Hemispherical Sensor
//======================================================================================= 
template<typename T>
HemisphericalSensor<T>::HemisphericalSensor()
    :m_theta_cap(0.0)
{;}

template<typename T>
HemisphericalSensor<T>::HemisphericalSensor(int precision)
{
    m_theta_cap = degree_to_radian(5.287595);
    switch(precision)
    {
        case 0:  break;
        case 1:  m_theta_cap = degree_to_radian(1.987071);  break;
        case 2:  m_theta_cap = degree_to_radian(0.4998442); break;
        case 3:  m_theta_cap = degree_to_radian(0.3512243); break;
        case 4:  m_theta_cap = degree_to_radian(0.1119462); break;
        default: std::cout << "Precision is not in a correct range [1;4], used the default value instead" << std::endl; break;
    }
    build_hemispherical_sensor();
}

template<typename T>
void HemisphericalSensor<T>::add(double theta, double phi, T value)
{
    for(size_t ring = 0; ring < m_sensor_rings.size(); ring++)
    {
        if(is_in_ring(ring,theta))
        {
            size_t ringPatchId = size_t(phi/m_sensor_rings[ring].phi_step);
            if(ringPatchId < m_sensor_rings[ring].patch_count)
            {
                size_t patchId = m_sensor_rings[ring].base_index + ringPatchId;
                m_sensor_data[patchId].accumulate( reinterpret_cast<SensorDataInterface*>(&value) );
            }
            else
            {
                size_t lastId = m_sensor_rings[ring].base_index + m_sensor_rings[ring].patch_count - 1;
                m_sensor_data[lastId].accumulate( reinterpret_cast<SensorDataInterface*>(&value) );
            }
            return;
        }
    }
}

template<typename T>
T HemisphericalSensor<T>::fetch(double theta, double phi) const
{
    for(size_t ring = 0; ring < m_sensor_rings.size(); ring++)
    {
        if(is_in_ring(ring,theta))
        {
            size_t ringPatchId = size_t(phi/m_sensor_rings[ring].phi_step);
            if(ringPatchId < m_sensor_rings[ring].patch_count)
            {
                size_t patchId = m_sensor_rings[ring].base_index + ringPatchId;
                return(m_sensor_data[patchId]);
            }
            else
            {
                size_t lastId = m_sensor_rings[ring].base_index + m_sensor_rings[ring].patch_count - 1;
                return(m_sensor_data[lastId]);
            }
        }
    }
    return T();
}

template<typename T>
T HemisphericalSensor<T>::fetch(size_t patchid) const
{
    if(patchid < m_sensor_data.size())
        return(m_sensor_data[patchid]);
    return T();
}

template<typename T>
double HemisphericalSensor<T>::patchArea() const
{
    return( S_2_PI * (1.0 - cos( m_theta_cap )) );
}


template<typename T>
size_t HemisphericalSensor<T>::patchCount() const
{
    return m_sensor_data.size();
}

template<typename T>
void HemisphericalSensor<T>::patchCoordinates(size_t patchid, double & theta, double & phi) const
{
    if(patchid == 0){theta = 0.0; phi = 0.0; return;}
    m_sensor_patchs[patchid].center(theta,phi);
}

template<typename T>
bool HemisphericalSensor<T>::patchCoordinates(double theta_i, double phi_i, double & theta_o, double & phi_o) const
{
    theta_o = 0.0;
    phi_o = 0.0;
    for(size_t ring = 0; ring < m_sensor_rings.size(); ring++)
    {
        if(is_in_ring(ring,theta_i))
        {
            size_t ringPatchId = size_t(phi_i/m_sensor_rings[ring].phi_step);
            if(ringPatchId < m_sensor_rings[ring].patch_count)
            {
                size_t patchId = m_sensor_rings[ring].base_index + ringPatchId;
                m_sensor_patchs[patchId].center(theta_o,phi_o);
            }
            else
            {
                size_t lastId = m_sensor_rings[ring].base_index + m_sensor_rings[ring].patch_count - 1;
                m_sensor_patchs[lastId].center(theta_o,phi_o);
            }
            return(true);
        }
    }
    return(false);
}


template<typename T>
void HemisphericalSensor<T>::scale(float scale_factor)
{ 
    for(size_t patchId=0; patchId<m_sensor_patchs.size(); patchId++)
    {
        m_sensor_data[patchId].scale(scale_factor);
    }
}

template<typename T>
void HemisphericalSensor<T>::serialize(std::ofstream & stream) const
{
    size_t nof_sensor_data = this->m_sensor_data.size();
    size_t nof_sensor_rings = this->m_sensor_rings.size();
    size_t nof_sensor_patchs = this->m_sensor_patchs.size();

    stream.write( (char*) &this->m_theta_cap, sizeof(double));
    stream.write( (char*) &nof_sensor_rings, sizeof(size_t));
    stream.write( (char*) &m_sensor_rings[0], nof_sensor_rings * sizeof( SensorRing ));
    stream.write( (char*) &nof_sensor_patchs, sizeof(size_t));
    stream.write( (char*) &m_sensor_patchs[0], nof_sensor_patchs * sizeof( SensorPatch ));
    stream.write( (char*) &nof_sensor_data, sizeof(size_t));
    for(size_t i=0; i<nof_sensor_data; i++)
    {
        m_sensor_data[i].serialize(stream);
    }
}

template<typename T>
void HemisphericalSensor<T>::unserialize(std::ifstream & stream)
{
    /* We clear the sensor vectors */
    clear_hemispherical_sensor();

    // stream.read( (char*) &this->m_theta_cap, sizeof(double) );
    stream.read( (char*) &this->m_theta_cap, sizeof(double));

    size_t nof_rings = 0;
    stream.read( (char*) &nof_rings, sizeof(size_t));
    this->m_sensor_rings.resize(nof_rings);
    stream.read( (char*) &m_sensor_rings[0], m_sensor_rings.size() * sizeof(m_sensor_rings[0]));

    size_t nof_patchs = 0;
    stream.read( (char*) &nof_patchs, sizeof(size_t));
    this->m_sensor_patchs.resize(nof_patchs);
    stream.read( (char*) &m_sensor_patchs[0], m_sensor_patchs.size() * sizeof(m_sensor_patchs[0]));
    
    size_t nof_values = 0;
    stream.read( (char*) &nof_values, sizeof(size_t));
    this->m_sensor_data.resize(nof_values);
    for(size_t i=0; i<this->m_sensor_data.size(); i++)
    {
        m_sensor_data[i].unserialize(stream);
    }
}

template<typename T>
void HemisphericalSensor<T>::reset()
{
    for(size_t patchId=0; patchId<m_sensor_patchs.size(); patchId++)
    {
        m_sensor_data[patchId] = T();
    }
}

template<typename T>
void HemisphericalSensor<T>::build_hemispherical_sensor()
{
    std::vector<TSSAnnulus> params;
    double theta_0, theta_1;
    double radius_0, radius_1;
    size_t k_0, k_1; 

    k_0     = 1;   
    theta_0 = m_theta_cap;
    radius_0 = radius(theta_0);

    params.push_back( TSSAnnulus(1,theta_0,radius_0) );

    while(theta_0 < S_PI_2)
    {
        //- ideal parameters
        theta_1 = next_theta(theta_0, k_0, 1.0);
        radius_1 = radius(theta_1);
        k_1 = next_k(radius_0,radius_1,k_0);
        //- corrected parameters
        theta_1 = next_theta_corrected(m_theta_cap,theta_0,k_0,k_1);
        radius_1 = radius(theta_1);
        params.push_back( TSSAnnulus(k_1,theta_1,radius_1) );

        radius_0 = radius_1;
        theta_0 = theta_1;
        k_0 = k_1;
    }

    /* creating sensor rings */
    theta_0 = 0.0;
    k_0 = 0;
    m_sensor_rings.reserve(params.size());
    for(size_t r = 0; r < params.size(); r++)
    {
        theta_1 = params[r].theta;
        k_1 = params[r].k;

        size_t count = k_1-k_0;

        SensorRing ring;
        ring.theta_min  = theta_0;
        ring.theta_max  = theta_1;
        ring.phi_step = S_2_PI / static_cast<double>(count);
        ring.patch_count = count;
        ring.base_index = m_sensor_patchs.size();

        /* creating patches in the ring */
        double patch_phi = 0.0;
        for(size_t pid = 0; pid < ring.patch_count; pid++)
        {
            m_sensor_patchs.push_back( SensorPatch(theta_0, theta_1, patch_phi, patch_phi+ring.phi_step) );
            patch_phi += ring.phi_step;
        }
        m_sensor_rings.push_back(ring);

        theta_0 = theta_1;
        k_0 = k_1;
    }

    m_sensor_data.resize(m_sensor_patchs.size(),T()); 
}

template<typename T>
void HemisphericalSensor<T>::clear_hemispherical_sensor()
{
    this->m_sensor_data.clear();
    this->m_sensor_rings.clear();
    this->m_sensor_patchs.clear();
}

template<typename T>
bool HemisphericalSensor<T>::is_in_ring(size_t ringIndex, double theta) const
{
    return( theta>=m_sensor_rings[ringIndex].theta_min && theta <=m_sensor_rings[ringIndex].theta_max );
}