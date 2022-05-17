# Microfacet BSDFs Generated from NDFs and Explicit Microgeometry

Microfacet distributions are considered nowadays as a reference for physically plausible BSDF representations. Many authors have focused on their physical and mathematical correctness, while introducing means to enlarge the range of possible appearances. This paper is dedicated to Normal Distribution Functions (NDFs), and the influence of their shape on the rendered material aspect. We provide a complete framework for studying the impact of NDFs on the observed Bidirectional Scattering Distribution Functions (BSDFs). In order to explore very general NDFs, manually controlled by the user, and including anisotropic materials, we propose to use a piecewise continuous representation. It is derived with its associated Smith shadowing-masking function and importance sampling formulations for ensuring efficient global illumination computations. A new procedure is also proposed in this paper for generating an explicit geometric micro-surface, used to evaluate the validity of analytic models and multiple scattering effects. The results are produced with a computer-generated process using path tracing. They show that this generation procedure is suitable with any NDF model, independently from its shape complexity.<br > 
[Link to project page](https://virtualgonio.pages.xlim.fr/)

## News
*This project is archived and its currently being refactored, a new version will arrive soon*

- 17/05/2022 : 
    * **Migrating** website and source code to newer forge (fusionforge->gitlab) 
    * **Fixed** small mistake due to missing radius correction during Sensor creation.
- 08/03/2021 : 
    * **Added** Dielectrics surface material support.
    * **Added** and Tekari bsdf file converter. 
    * **Added** simple gonio threading option in `complete_workflow.py` (requires enough memory).  
    * **Fixed** bad embree scene initialization.
- 15/01/2021 : Initial release


## Getting Started

We provide a full user manual here [MANUAL.md](MANUAL.md)

## Issues
While refactoring we aknowledge these issues:
- Can't use more than 128 samples-per-facets on a 4096^2 surface due to overflow (this will be taken into account for future versions)

If you encounter any problems, please feel free to report them to us by e-mail.


## Contributors
- [Mickaël Ribardière](https://mribar03.bitbucket.io)[^1] , Associate Professor
- [Benjamin Bringier](http://www.sic.sp2mi.univ-poitiers.fr/bringier)[^1] , Associate Professor
- [Arthur Cavalier](https://h4w0.frama.io/pages/)[^1] , Research Engineer
- [Lionel Simonot](https://www.researchgate.net/profile/Lionel_Simonot)[^2] , Associate Professor
- [Daniel Meneveaux](http://d-meneveaux.blogspot.fr/)[^1] , Professor

[^1]: Université de Poitiers - XLIM research institute UMR CNRS 7252  

[^2]: Université de Poitiers - PPRIME research institute CNRS UPR 3346

## License
This research code is licensed under MIT License.
This project adapts the Spectrum class of the [PBRT-V3](https://pbrt.org/index.html) renderer provided by Pharr, Jakob and Humphreys which is licensed under BSD-v2 License.
This project uses the following libraries :
- pre-build binaries of [embree](https://www.embree.org/index.html) which is licensed under Apache 2.0 License.
- [tinyexr](https://github.com/syoyo/tinyexr) which is licensed under 3-Clause BSD.
- [tinyobjloader](https://github.com/tinyobjloader/tinyobjloader) which is licensed under MIT License.
- [stb](https://github.com/nothings/stb) image libraries (std_image.h and stb_image_write.h) which are licensed under Public Domain.

