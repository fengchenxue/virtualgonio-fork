#ifndef _HEMISPHERICAL_SENSOR_HPP_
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
#define _HEMISPHERICAL_SENSOR_HPP_

#include <iostream>
#include <fstream>
#include <vector>
#include <type_traits>

/**
 * @brief Sensor data interface  
 * 
 * In order to fully work, the sensor will need these requirements:
 *  - a default constructor to properly initialize the data (zeros)
 *  - overloading the serialize function
 *  - overloading the unserialize function
 *  - overloading the scale function with a scalar (to normalization the measured data)
 *  - overloading the accumulate function which requires you dynamic_cast to your derived type
 * 
 * ex: 
 * 
 * You can use your own custom class if it fills these criterias. 
 * This interface ensure the good behavior of your custom type.
 */
class SensorDataInterface
{
    public:
        virtual void serialize(std::ostream &) const = 0;
        virtual void unserialize(std::istream &) = 0;
        virtual void accumulate(SensorDataInterface * sdata) = 0;
        virtual void scale(float factor) = 0;
};

/**
 * @brief Sensor Spherical Patch
 */
struct SensorPatch
{
    double corner_min[2]; /**< Bottom left patch corner (theta;phi) */
    double corner_max[2]; /**< Top right patch corner (theta;phi) */ 

    /**
     * @brief Default Constructor
     */
    SensorPatch()
    {
        corner_min[0] = 0.0; 
        corner_min[1] = 0.0;
        corner_max[0] = 0.0; 
        corner_max[1] = 0.0;
    }

    /**
     * @brief Parametric Constructor
     */
    SensorPatch(double thmin, double thmax, double phmin, double phmax)
    {
        corner_min[0] = thmin; 
        corner_min[1] = phmin;
        corner_max[0] = thmax; 
        corner_max[1] = phmax;
    }

    /**
     * @brief Compute the center of the patch
     * @param theta     OUT: center theta angle
     * @param phi       OUT: center phi angle
     */
    void center(double & theta, double & phi) const
    {
        theta   = corner_min[0] + 0.5*(corner_max[0] - corner_min[0]); 
        phi     = corner_min[1] + 0.5*(corner_max[1] - corner_min[1]); 
    }
};

/**
 * @brief Sensor Theta Ring Segment 
 */
struct SensorRing
{
    double  theta_min   = 0.0;  /**< Theta at the bottom of the ring segment    */
    double  theta_max   = 0.0;  /**< Theta at the top of the ring segment       */
    double  phi_step    = 0.0;  /**< Phi step between two patches in the ring   */
    size_t  base_index  = 0;    /**< Base Index of the ring in the patch buffer */
    size_t  patch_count = 0;    /**< Number of patch in the ring                */
};


/**
 * @brief Hemispherical Sensor
 * 
 * This class models a Hemispherical Sensor based on the following paper :
 * (2012) A general rule for disk and hemisphere partition into equal-area cells
 * By Benoit Beckers and Pierre Beckers
 * 
 * Sensor's computations are in local tangent space (z is up).
 * 
 * @tparam T    the templated type is the measure unit.
 * 
 * This templated type must have inherited the following properties (if you use you own custom type):
 * - a default constructor to properly initialize the data (zeros)
 * - overloading the *= operator with a scalar (float) (for example: scaling the data by the cells area)
 * - overloading the += operator to accumulate values in a cell.  
 * - overloading the << operator to write an output data file
 * - overloading the >> operator to read an input data file
 * To ensure a good behaviour you must inherit the SensorDataInterface (top of this file).
 */
template<typename T>
class HemisphericalSensor
{
    static_assert(std::is_convertible<T*,SensorDataInterface*>::value, "The measured type must be derived from SensorDataInterface.");

    private:
        std::vector<T>              m_sensor_data;      /**< The measured data */
        std::vector<SensorPatch>    m_sensor_patchs;    /**< The associated spherical patch */
        std::vector<SensorRing>     m_sensor_rings;     /**< The ring segment of the sensor */
        double                      m_theta_cap;        /**< The sensor initial seed */

    public:
        /**
         * @brief Default constructor
         */
        HemisphericalSensor();

        /**
         * @brief Construct a new Hemispherical Sensor object
         * @param precision  Defines the sensor precision (in range [1,4])
         */
        HemisphericalSensor(int precision);

        /**
         * @brief Accumulate a value in the sensor in the following spherical direction. 
         * 
         * @param theta     the spherical theta coordinate
         * @param phi       the spherical phi coordinate
         * @param value     the input value to accumulate
         */
        void add(double theta, double phi, T value);

        /**
         * @brief Fetch the sensor at the following spherical direction
         * 
         * @param theta     the spherical theta coordinate
         * @param phi       the spherical phi coordinate
         * @return T        the fetched value
         */
        T fetch(double theta, double phi) const;

        /**
         * @brief Fetch the ith patch of the sensor
         * 
         * @param patchid   the patch index
         * @return T        the fetched value
         */
        T fetch(size_t patchid) const;

        /**
         * @brief Get the patch center spherical coordinate
         * 
         * @param patchid   the patch index
         * @param theta     the zenithal patch center coordinate
         * @param phi       the azimuthal patch center cordinate
         */
        void patchCoordinates(size_t patchid, double & theta, double & phi) const;
        
        /**
         * @brief Get the patch center spherical coordinate
         * 
         * @param theta_i   the requested spherical patch coordinates
         * @param phi_i     the requested spherical patch coordinates
         * @param theta_o   the zenithal patch center coordinate
         * @param phi       the azimuthal patch center cordinate
         * @return boolean  true if found, false otherwise
         */
        bool patchCoordinates(double theta_i, double phi_i, double & theta_o, double & phi_o) const;


        
        /**
         * @brief Get the patch area
         */
        double patchArea() const;

        /**
         * @brief Get the patch count
         */
        size_t patchCount() const;

        /**
         * @brief Scale the sensors values by a scalar
         */
        void scale(float scale_factor);

        /**
         * @brief Write the sensor data in a filestream
         */
        void serialize(std::ofstream & stream) const;

        /**
         * @brief Read the sensor data from a filestream
         */
        void unserialize(std::ifstream & stream);


        /**
         * @brief Reset the sensor values
         */
        void reset();

    private:
        bool is_in_ring(size_t ringIndex, double theta) const;
        void build_hemispherical_sensor();
        void clear_hemispherical_sensor();

};

#include "HemisphericalSensor.inl"

#endif/*_HEMISPHERICAL_SENSOR_HPP_*/