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
#define TINYOBJLOADER_IMPLEMENTATION
#include "EmbreeHelpers.hpp"
#include <iostream>         //- std:: cout,endl
#include <unordered_map>    //- std:: unordered_map

//-- hash(vec3f) using the same method as GLM
static inline void hash_combine(size_t & seed, size_t hash) 
{ 
    hash += 0x9e3779b9 + (seed << 6) + (seed >> 2); 
    seed ^= hash; 
}

namespace std
{
    template<>
    struct hash<Vec3f>
    {
        size_t operator()(const Vec3f & v) const
        {
            size_t seed = 0;
            hash<scalar> hasher;
            hash_combine(seed, hasher(v.x));
            hash_combine(seed, hasher(v.y));
            hash_combine(seed, hasher(v.z));
            return(seed);
        }
    };
}


namespace EmbreeUtil
{

    void error_callback_function(void* userPtr, enum RTCError error, const char* str)
    {
        std::cout << "Error   : " << error << std::endl;
        std::cout << "Message : " << str << std::endl;
    }
    
    RTCDevice create_device()
    {
        RTCDevice device = rtcNewDevice(NULL);
        if(nullptr == device)
        {
            std::cout << "Error " << rtcGetDeviceError(NULL) << " : cannot create device" << std::endl;
            return(nullptr);
        }
        rtcSetDeviceErrorFunction(device, EmbreeUtil::error_callback_function, NULL);
        return(device);
    }

    RTCScene initialize_scene_geometry(RTCDevice device, const std::vector<Vec3f> & buff_vertices, const std::vector<uint32_t> & buff_indices)
    {
        RTCScene scene = rtcNewScene(device);
               
        RTCGeometry geom = rtcNewGeometry(device, RTC_GEOMETRY_TYPE_TRIANGLE);
        float* vertices = (float*)rtcSetNewGeometryBuffer(
            geom,
            RTC_BUFFER_TYPE_VERTEX,
            0,
            RTC_FORMAT_FLOAT3,
            3 * sizeof(float),
            buff_vertices.size()
        );

        unsigned int* indices = (unsigned int*)rtcSetNewGeometryBuffer(
            geom,
            RTC_BUFFER_TYPE_INDEX,
            0,
            RTC_FORMAT_UINT3,
            3 * sizeof(unsigned int),
            buff_indices.size() / 3
        );

        //-- Recopy buffers into these two array
        // memcpy(vertices,buff_vertices.data(),3*sizeof(float)*buff_vertices.size());
        // memcpy(indices,buff_indices.data(),sizeof(unsigned int)*buff_indices.size());

        //-- Recopy buffers into these two array
        for (int i = 0; i < buff_vertices.size(); i++)
        {
            vertices[3 * i + 0] = static_cast<float>( buff_vertices[i].x );
            vertices[3 * i + 1] = static_cast<float>( buff_vertices[i].y );
            vertices[3 * i + 2] = static_cast<float>( buff_vertices[i].z );
        }
        for (int i = 0; i < buff_indices.size(); i++)
        {
            indices[i] = buff_indices[i];
        } 


        rtcCommitGeometry(geom);
        rtcAttachGeometry(scene, geom); // return geometry ID (but here we know it's 0) 
        rtcReleaseGeometry(geom);
        return(scene);
    }

    struct RTCRayHit raytrace(const RTCScene & scene, const Vec3f & ro, const Vec3f & rd)
    {
        struct RTCIntersectContext context;
        rtcInitIntersectContext(&context);
        struct RTCRayHit rayhit;
        /* set ray origin */
        rayhit.ray.org_x = static_cast<float>( ro.x );
        rayhit.ray.org_y = static_cast<float>( ro.y );
        rayhit.ray.org_z = static_cast<float>( ro.z );
        /* set ray direction */
        rayhit.ray.dir_x = static_cast<float>( rd.x );
        rayhit.ray.dir_y = static_cast<float>( rd.y );
        rayhit.ray.dir_z = static_cast<float>( rd.z );
        /* set ray tnear to 0 */
        rayhit.ray.tnear = 0;
        /* set ray tfar to MaxFloat */
        rayhit.ray.tfar = std::numeric_limits<float>::infinity();
        rayhit.ray.mask = 0;
        rayhit.ray.flags = 0;
        /* initialize ids */
        rayhit.hit.primID = RTC_INVALID_GEOMETRY_ID;
        rayhit.hit.geomID = RTC_INVALID_GEOMETRY_ID;
        rayhit.hit.instID[0] = RTC_INVALID_GEOMETRY_ID;
        rtcIntersect1(scene, &context, &rayhit);
        return(rayhit);
    }

    Vec3f retrieve_position(const struct RTCRayHit & hit, const Vec3f & ro, const Vec3f & rd)
    {
        return(ro + ToScalar(hit.ray.tfar) * rd);
    }

    Vec3f retrieve_normal(const struct RTCRayHit & hit)
    {
        return normalize_3f(Vec3f(hit.hit.Ng_x, hit.hit.Ng_y, hit.hit.Ng_z));
    }

    bool is_hit(const struct RTCRayHit & hit)
    {
        return(hit.hit.geomID != RTC_INVALID_GEOMETRY_ID);
    }

    bool load_mesh_data(std::string filename, std::vector<Vec3f> * buff_vertices, std::vector<uint32_t> * buff_indices, AABB * bounding_box)
    {
        tinyobj::attrib_t attrib;
        std::vector<tinyobj::shape_t> shapes;
        std::vector<tinyobj::material_t> materials;
        std::string warn, err;
                
        bool res = tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err, filename.c_str());
        
        if (!warn.empty())
            printf("%s\n",warn.c_str());
        if (!err.empty()) 
            printf("%s\n",err.c_str());
        if (!res) 
            printf("An error occured when loading a mesh");
        if(!err.empty() || !res)
        {
            return(res);
        }

        unsigned int nb_vertices  = 0;
        unsigned int nb_triangles = 0;
        std::unordered_map<Vec3f, uint32_t> unique_vertices;
        
        std::vector<Vec3f> vertices;
        std::vector<uint32_t> indices;
        *bounding_box = AABB();

        for (const auto& shape : shapes) 
        {
            size_t index_offset = 0;
            for(size_t f=0; f < shape.mesh.num_face_vertices.size(); f++)
            {
                size_t vertices_per_face = shape.mesh.num_face_vertices[f];
                if(vertices_per_face > 3)
                {
                    printf("POLYGONAL FACES NOT SUPPORTED\n");
                    return(false);
                }

                for(size_t vf = 0; vf < 3; vf++)
                {
                    tinyobj::index_t idx = shape.mesh.indices[index_offset + vf];
                    Vec3f new_vertex(
                        attrib.vertices[3*idx.vertex_index+0],
                        attrib.vertices[3*idx.vertex_index+1],
                        attrib.vertices[3*idx.vertex_index+2]
                    );

                    if(unique_vertices.count(new_vertex) == 0) 
                    {
                        unique_vertices[new_vertex] = static_cast<uint32_t>(vertices.size());
                        vertices.push_back(new_vertex);
                        bounding_box->expand(new_vertex);
                        nb_vertices++;
                    }
                    indices.push_back(unique_vertices[new_vertex]);
                }
                index_offset+=3;
                nb_triangles++;
            }
        }
        buff_vertices->insert(buff_vertices->end(),   vertices.begin(),   vertices.end());
        buff_indices->insert(buff_indices->end(),     indices.begin(),    indices.end());
        return(true);
    }


    void commit_scene(RTCScene scene)
    {
        rtcCommitScene(scene); 
    }

    void release_scene(RTCScene scene)
    {
        rtcReleaseScene(scene);
    }

    void release_device(RTCDevice device)
    {
        rtcReleaseDevice(device);
    }

}