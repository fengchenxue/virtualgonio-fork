#ifndef _GONIO_SENSOR_HPP_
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
#define _GONIO_SENSOR_HPP_

#include <fstream>  //- std:: ifstream

#include "Math.hpp"
#include "Spectrum.hpp"
#include "HemisphericalSensor.hpp"

enum class SensorID
{
    REFLECT,
    REFRACT
};

class GonioSensor
{
    private:
        //-- Hemispherical sensors (reflective part (i.e. Diffuse, Conductor, Mirror, Dielectrics))
        HemisphericalSensor<Spectrum> m_reflect_L1;
        HemisphericalSensor<Spectrum> m_reflect_L2;
        //-- Hemispherical sensors (refractive part (i.e. Dielectrics))
        HemisphericalSensor<Spectrum> m_refract_L1;
        HemisphericalSensor<Spectrum> m_refract_L2;

    public:
        GonioSensor(int sensor_precision);
        GonioSensor(std::ifstream & stream, bool isDielectric);
        ~GonioSensor();

        /**
         * @brief Clear all the hemispherical sensors.
         */
        void clearSensors();

        /**
         * @brief Add a value in the sensor
         * 
         * @param theta     output theta 
         * @param phi       output phi
         * @param value     Value captured by the sensor
         */
        void pushReflectiveL1(scalar theta, scalar phi, Spectrum value);
        void pushReflectiveL2(scalar theta, scalar phi, Spectrum value);
        void pushRefractiveL1(scalar theta, scalar phi, Spectrum value);
        void pushRefractiveL2(scalar theta, scalar phi, Spectrum value);
        
        /**
         * @brief Writing Sensor data in a file stream
         * 
         * This function write sensors value in the stream
         * 
         * @param stream    An opened filestream
         * @param count     Number of values pushed in the sensor
         */
        void writeReflectivePart(std::ofstream & stream, int count);
        void writeRefractivePart(std::ofstream & stream, int count);

        scalar computeReflectedEnergyL1(SensorID requested_sensor) const;
        scalar computeReflectedEnergyL2(SensorID requested_sensor) const;
        
        void fetch_sensor_data(SensorID requested_sensor, scalar theta, scalar phi, Spectrum & array_L1, Spectrum & L2) const;
        bool fetch_sensor_direction(double theta, double phi, double & theta_o, double & phi_o) const;

        size_t patchesPerSensor() const;
        scalar patchArea() const;
        void getPatchCoordinates(size_t patchId, double & theta, double & phi) const;
};




#endif/*_GONIO_SENSOR_HPP_*/
