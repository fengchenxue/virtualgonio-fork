#ifndef _IOR_HPP_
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
#define _IOR_HPP_

#include "Spectrum.hpp"
#include <iostream> //- std: cout, endl
#include <cctype>   //- std: to_lower
#include <fstream>  //- std: ifstream
#include <sstream>  //- std: istringstream

//=======================================================================================  
//=== Dielectric IOR
//=======================================================================================  
struct IORDielectric
{
    const char* name;
    float       ior_value;
};

//-- Values from Hecht, Optics (4th edition)
static IORDielectric dielectric_ior_data[]  = {
    { "vacuum",                1.0f         },
    { "helium",                1.000036f    },
    { "hydrogen",              1.000132f    },
    { "air",                   1.000277f    },
    { "carbon dioxide",        1.00045f     },
    //////////////////////////////////////
    { "water",                 1.3330f      },
    { "acetone",               1.36f        },
    { "ethanol",               1.361f       },
    { "carbon tetrachloride",  1.461f       },
    { "glycerol",              1.4729f      },
    { "benzene",               1.501f       },
    { "silicone oil",          1.52045f     },
    { "bromine",               1.661f       },
    //////////////////////////////////////
    { "water ice",             1.31f        },
    { "fused quartz",          1.458f       },
    { "pyrex",                 1.470f       },
    { "acrylic glass",         1.49f        },
    { "polypropylene",         1.49f        },
    { "bk7",                   1.5046f      },
    { "sodium chloride",       1.544f       },
    { "amber",                 1.55f        },
    { "pet",                   1.5750f      },
    { "diamond",               2.419f       },
    //////////////////////////////////////
    { nullptr,                 0.0f         }
};


namespace IOR
{
    inline float lookup_dielectric_ior(const std::string & name)
    {
        std::string name_lower_case;
        name_lower_case.resize( name.length() );
        std::transform(
            name.begin()                                ,
            name.end()                                  ,
            name_lower_case.begin()                     ,
            [](unsigned char c) {return std::tolower(c);}
        );      
        
        IORDielectric * ior = dielectric_ior_data;
        while(ior->name)
        {
            if(ior->name == name_lower_case)
                return(ior->ior_value);
            ior++;
        }

        std::cout << "Requested Dielectric is not on the list !" << std::endl;
        std::cout << "IOR available are : " << std::endl;
        for(ior = dielectric_ior_data; ior->name != nullptr; ior++)
        {
            std::cout << "# - " << ior->name << std::endl;
        } 
        std::cout << "Returned Air IOR" << std::endl;
        return(dielectric_ior_data[3].ior_value);
    }

    inline bool lookup_conductor_ior(const std::string & material_name, Spectrum *data)
    {
        std::ifstream fs;
        fs.open(material_name.c_str());
        if(!fs.is_open()) 
        {
            std::cout << "Failed to read the input distribution file" << std::endl;
            return(false);
        }

        float wavelength, val;
        std::vector<float> lambda;
        std::vector<float> values;
        std::string linebuffer;
        std::istringstream istr;
        while(getline(fs,linebuffer))
        {
            if(linebuffer[0] == '#' || linebuffer.size()==0)
                continue;

            istr = std::istringstream(linebuffer);
            istr >> wavelength >> val;
            lambda.push_back(wavelength);
            values.push_back(val);
        }
      
        *data = Spectrum::fromSampled(lambda.data(),values.data(),(int) values.size());
        return(true);
    }
}

#endif/*_IOR_HPP_*/