#ifndef _EMBREE_HELPERS_H_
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
#define _EMBREE_HELPERS_H_

//-- VirtualGonio Library
#include "Math.hpp"
//-- ThirdParty Libraries
#include "embree3/rtcore.h"
#include "tinyobjloader/tiny_obj_loader.h"

#include <iostream>
#include <vector>

namespace EmbreeUtil
{
    /**
     * @brief Loading a triangle mesh and computing its bounding box
     * 
     * @param filename      Path to the Mesh file
     * @param buff_vertices buffer containing vertex positions 
     * @param buff_indices  buffer containing vertex indices
     * @param bounding_box  mesh bounding box
     * @return              returns true if mesh is successfully loaded 
     */
    bool load_mesh_data(std::string filename, std::vector<Vec3f> * buff_vertices, std::vector<uint32_t> * buff_indices, AABB * bounding_box);
    
    /**
     * @brief Custom error callback function 
     * 
     * This function is used to display Embree errors and is required by the embree api.
     * 
     * @param userPtr   Custom User Data
     * @param error     Embree Error Type
     * @param str       Embree Error Message
     */
    void error_callback_function(void* userPtr, enum RTCError error, const char* str);


    /**
     * @brief Initialize Embree device
     * @return RTCDevice  return the device if created, nullptr otherwise
     */
    RTCDevice create_device(void);

    /**
     * @brief Link the scene geometry to Embree and setup and Embree Scene
     * 
     * @param device        Embree Device (must be initialized)
     * @param buff_vertices buffer containing vertex positions 
     * @param buff_indices  buffer containing vertex indices
     * @return RTCScene     The constructed embree scene
     */
    RTCScene initialize_scene_geometry(RTCDevice device, const std::vector<Vec3f> & buff_vertices, const std::vector<uint32_t> & buff_indices);

    /**
     * @brief Launch the ray into the scene
     * 
     * @param scene                 Embree Scene
     * @param ro                    The ray origin
     * @param rd                    The ray direction
     * @return struct RTCRayHit     Embree RayHit struct 
     */
    struct RTCRayHit raytrace(const RTCScene & scene, const Vec3f & ro, const Vec3f & rd);

    /**
     * @brief Retrieve the intersection position
     * 
     * @param hit       Embree RayHit struct
     * @param ro        The ray origin
     * @param rd        The ray direction
     * @return Vec3f    The world position at intersection
     */
    Vec3f retrieve_position(const struct RTCRayHit & hit, const Vec3f & ro, const Vec3f & rd);

    /**
     * @brief Retrieve the intersection geometric normal
     * 
     * @param hit       Embree RayHit struct
     * @return Vec3f    The geometric normal at intersection
     */
    Vec3f retrieve_normal(const struct RTCRayHit & hit);

    /**
     * @brief Check if the ray hit the scene
     * 
     * @param hit       Embree RayHit struct
     * @return true     the ray hits the scene     
     * @return false    the ray misses the scene
     */
    bool is_hit(const struct RTCRayHit & hit);

    /**
     * @brief commit the scene to embree 
     */
    void commit_scene(RTCScene scene);
    
    /**
     * @brief release the embree scene 
     */
    void release_scene(RTCScene scene);
    
    /**
     * @brief release the embree device
     */
    void release_device(RTCDevice device);
}

#endif/*_EMBREE_HELPERS_H_*/