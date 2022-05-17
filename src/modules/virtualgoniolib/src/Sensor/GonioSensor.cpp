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
#include "GonioSensor.hpp"

GonioSensor::GonioSensor(int sensor_precision)
    :m_reflect_L1(sensor_precision), m_reflect_L2(sensor_precision), m_refract_L1(sensor_precision), m_refract_L2(sensor_precision)
{;}

GonioSensor::GonioSensor(std::ifstream & stream, bool isDielectric)
    :m_reflect_L1(), m_reflect_L2(), m_refract_L1(), m_refract_L2()
{
    m_reflect_L1.unserialize(stream);
    m_reflect_L2.unserialize(stream);
    if(isDielectric)
    {
        m_refract_L1.unserialize(stream);
        m_refract_L2.unserialize(stream);
    }
}

GonioSensor::~GonioSensor()
{
    clearSensors();
}

void GonioSensor::clearSensors()
{
    m_reflect_L1.reset();
    m_reflect_L2.reset();
    m_refract_L1.reset();
    m_refract_L2.reset();
}

void GonioSensor::pushReflectiveL1(scalar theta, scalar phi, Spectrum value)
{
    m_reflect_L1.add(theta,phi,value);
}

void GonioSensor::pushReflectiveL2(scalar theta, scalar phi, Spectrum value)
{
    m_reflect_L2.add(theta,phi,value);
}

void GonioSensor::pushRefractiveL1(scalar theta, scalar phi, Spectrum value)
{
    m_refract_L1.add(theta,phi,value);
}

void GonioSensor::pushRefractiveL2(scalar theta, scalar phi, Spectrum value)
{
    m_refract_L2.add(theta,phi,value);
}

void GonioSensor::writeReflectivePart(std::ofstream & stream, int count)
{
    float scale_factor = 1.f / (count * static_cast<float>(m_reflect_L1.patchArea()) );
    m_reflect_L1.scale(scale_factor);
    m_reflect_L2.scale(scale_factor);
    m_reflect_L1.serialize(stream);
    m_reflect_L2.serialize(stream);
}

void GonioSensor::writeRefractivePart(std::ofstream & stream, int count)
{
    float scale_factor = 1.f / (count * static_cast<float>(m_refract_L1.patchArea()) );
    m_refract_L1.scale(scale_factor);
    m_refract_L2.scale(scale_factor);
    m_refract_L1.serialize(stream);
    m_refract_L2.serialize(stream);
}


scalar GonioSensor::computeReflectedEnergyL1(SensorID requested_sensor) const
{
    const HemisphericalSensor<Spectrum> * sensorL1 = &m_reflect_L1;
    if(requested_sensor==SensorID::REFRACT)
        sensorL1 = &m_refract_L1;

    scalar sensorArea = 0.f;
    Spectrum sum(0.f);
    for(size_t patchId = 0; patchId<sensorL1->patchCount(); patchId++)
    {
        sum += sensorL1->fetch(patchId);
        sensorArea += sensorL1->patchArea();
    }

    scalar samples = static_cast<scalar>(sensorL1->patchCount());
    sum *= sensorArea/samples;

    Vec3f result = sum.toRGB();
    return( dot_3f(result,Vec3f(0.3333f)) );
}

scalar GonioSensor::computeReflectedEnergyL2(SensorID requested_sensor) const
{
    const HemisphericalSensor<Spectrum> * sensorL2 = &m_reflect_L2;
    if(requested_sensor==SensorID::REFRACT)
        sensorL2 = &m_refract_L2;

    scalar sensorArea = 0.f;
    Spectrum sum(0.f);
    for(size_t patchId = 0; patchId<sensorL2->patchCount(); patchId++)
    {
        sum += sensorL2->fetch(patchId);
        sensorArea += sensorL2->patchArea();
    }

    scalar samples = static_cast<scalar>(sensorL2->patchCount());
    sum *= sensorArea/samples;

    Vec3f result = sum.toRGB();
    return( dot_3f(result,Vec3f(0.3333f)) );
}
        

void GonioSensor::fetch_sensor_data(SensorID requested_sensor, scalar theta, scalar phi, Spectrum & L1, Spectrum & L2) const
{
    if(requested_sensor == SensorID::REFLECT)
    {
        L1 = m_reflect_L1.fetch(theta,phi);
        L2 = m_reflect_L2.fetch(theta,phi);
    }
    else
    {
        L1 = m_refract_L1.fetch(theta,phi);
        L2 = m_refract_L2.fetch(theta,phi);
    }
}

bool GonioSensor::fetch_sensor_direction(double theta, double phi, double & theta_o, double & phi_o) const
{
    return(m_reflect_L1.patchCoordinates(theta,phi,theta_o,phi_o));
}


size_t GonioSensor::patchesPerSensor() const
{
    return( m_reflect_L1.patchCount() );
}

scalar GonioSensor::patchArea() const 
{
    return( m_reflect_L1.patchArea() );
}

void GonioSensor::getPatchCoordinates(size_t patchId, double & theta, double & phi) const
{
    m_reflect_L1.patchCoordinates(patchId,theta,phi);
}

