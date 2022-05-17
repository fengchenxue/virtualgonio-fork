
# User manual

[README](README.md) - [Link to project page](https://virtualgonio.pages.xlim.fr/)


## Supported platforms
We mainly develop the project on Windows 10 (using a Visual Studio 19) and on Linux. 

We ship embree (v3.11.0) precompiled library for theses two platforms with this application.

### Prerequisites

- **CMake** : to generate the build system and some source files (parameterization of scripts, absolute paths, etc.). 
- A compiler supporting **C++11**
- For the `create_figures.py` script you will need **Numpy**, **MatPlotLib** and **pytinyexr**. 

## Installation

You first need to extract the code from the archive.

Then, in order to create your build system, you just have to create a *build* directory and launch the CMake command.
~~~~~~bash
$> mkdir build
$> cd build/
$> cmake .. 
~~~~~~

You should have a visual studio solution if you are on Windows, or a Makefile if you are on a Linux distribution. 

### Windows using MSVC and Visual Studios

On Windows you can open the solution using Visual Studio and launch the `ALL_BUILD` target in Release configuration.
You can also launch the following command using the visual command prompt : 

~~~~~~bash
$> MSBuild ALL_BUILD.vcxproj /property:Configuration=Release;Platform=x64
~~~~~~

### Linux
On linux you just have to use the `make` command in the build directory.

~~~~~~bash
$> make
~~~~~~

# Usage and examples

When the project is built, you should have five executables in the folder `build/src/` :
- `distrib_to_surface` : Generates a surface mesh according to an input microfacet normal distribution function.
- `virtual_gonio` : Measures the BSDF of a surface mesh with a requested facet material.
- `plot_scattering` : Generates HDR plots of the measured BSDF (input data must be acquired using `virtual_gonio`). 
- `plot_slope_distribution` : Checks and Plots slope distribution of the generated mesh, slopemap.pfm and the input sampling distribution (input data must be generated using `distrib_to_surface`).
- `tekari_converter` : converts measured data to [Tekari](https://rgl.epfl.ch/software/Tekari) dataset format (input data must be acquired using `virtual_gonio`).

These programs can be used directly through the command line or by using a python script we provide.

## Python scripts

We provide scripts to facilitate the use of the application.

Python scripts are located in the `scripts/python/` directory. It is organised as follows :
- `workflow_default_parameters.py.in` is a dummy default file used by CMake to generate the default configuration script 
- `workflow_config.py` where YOU can parameterized the application
- `complete_workflow.py` which launch the application process
- `create_figures.py` which combines the resulting plots of the application to recreate figures of the supplementary materials.
- `plot_slope_distribution.py` which is used to check the behavior of the surface generation process.

To use the application you can adjust the parameters in the `workflow_config.py` file and launch `complete_workflow.py` :

~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~bash
complete_workflow.py :
optional:   --surface       < If enabled : Only generates distribution surfaces mesh >
optional:   --gonio         < If enabled : Only performs surface measurement in the virtual gonio-photometer >
optional:   --plot          < If enabled : Only create plots using the previously performed measurement>
optional:   --clean         < If enabled : Deletes all data directories of the requested steps >
optional:   --only-step     < INTEGER: Requested step to launch >
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

If launched without flag specifications (`--surface`, `--gonio`, `--plot`) the application will do the following steps in the **data\** directory:

- Generating the distributions files in **00-distribs\** directory
- Generating the materials files in **00-materials\** directory
- Generating surfaces in **01-surfaces\** using all the distribution files in **00-distribs\** directory
- You can see the whole iterative process in the **01-surfaces-stats\process** directory
- Measuring each surface in **01-surfaces\** and write measurements in **02-bsdfs** for each specified $(\theta_i;\phi_i)$ and each material description files in **00-materials\**
- Generating plots in **03-plots\** for each measurement file in **02-bsdfs**

After all these steps you must find in **03-plots\** a series of `.exr` files for each $(\theta_i;\phi_i)$:
- Plot of simulated $L_1$
- Plot of simulated $L_{2+}$
- Plot of analytic $L_1$ 
- a text file containing energy of all three plots.

Finally, you can combine all plots into PDF figures using the `create_figures.py` script. 
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~bash
create_figures.py :
optional:   --colormap      < STRING: The colormap to apply, default is "plasma" >
optional:   --biscale       < If enabled : Using a different scale between L1 and L2 for visibility>
optional:   --difference    < If enabled : Show the absolute error between analytic L1 and simulated one>
optional:   --clean         < If enabled : Deletes all figures in the directory >
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

For each $\phi_i$ you should have a PDF file containing a row of plots for each $\theta_i$ with all plots side by side.

![A crop of the generated figure](resources/figs/exemple_figure.JPG)


The `plot_slope_distribution.py` script can be used to check the behavior of the surface generation process.
When generating a surface from a distribution (`distrib_to_surface.exe`), if you enabled statistics (`enabled_statistics=True` in `workflow_config.py`) the script will add a directory named "slopes" in the surface statistics directory.
This directory contains now a figure (and 3 plots) of the analytic slope distribution, the sampled slopes used at the beginning of the generation process and the slopes of the last iteration of the process.

~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~bash
plot_slope_distribution.py :
optional:   --colormap      < STRING: The colormap to apply, default is "plasma" >
optional:   --clean         < If enabled : Deletes all figures in the directory >
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Finally, the `convert_to_tekari.py` converts all measured data (.dat in **02-bsdfs**) in [Tekari](https://rgl.epfl.ch/software/Tekari) data file format in `data/tekari` folder.

~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~bash
convert_to_tekari.py :
optional:   --clean         < If enabled : Reset the tekari folder (if exists) >
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

![A crop of the generated slope distribution figure](resources/figs/slope_distribution.JPG)

## Command line program

`distribution_to_surface` usage :
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~bash
distribution_to_surface :
required : --filename           < STRING : Input distribution file (.txt)  >
required : --output             < STRING : Output surface file (.obj) >
required : --statistics-dir     < STRING : Path to a directory to print output process data >
required : --statistics         < BOOLEAN : Generate temporary data >
optional : --constraint         < STRING : Path to a surface heightmap (.png) >
optional : --height-limit       < DOUBLE : Maximal height of the generated surface >
optional : --patch-size         < INT    : Size of the generated surface >
optional : --iterations         < INT    : Number of steps during the generation process >
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

`virtual_gonio` usage :
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~bash
virtual_gonio : 
required : --filename           < STRING : Distribution file (.txt) describing the NDF to measure >
required : --surface            < STRING : Mesh file containing the generated surface (WaveFront format .obj) >
required : --material           < STRING : Material description file (.txt) describing the surface material (conductor, mirror, etc.) >
required : --output             < STRING : Output filename >
required : --theta-i            < FLOAT  : Studied incidence $\theta_i$ >
required : --phi-i              < FLOAT  : Studied incidence $\phi_i$ >
optional : --sensor-precis      < INT    : Precision of the virtual gonioreflectometer (in range [1;4]) >
optional : --samples            < INT    : Number of samples per triangles > 
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

`plot_scattering` usage :
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~bash
plot_scattering :
required : --filename           < STRING : Data file (.dat) >
required : --header             < STRING : Header file (.txt) >
required : --output             < STRING : Output file name (no extension required) >
required : --theta-i            < FLOAT  : Studied incidence theta (radians) >
required : --phi-i              < FLOAT  : Studied incidence phi (radians) >
optional : --format             < INT    : Output file format (0:png (clamped), 1:exr, 2:hdr, 3:pfm) (default is exr) >
optional : --image-size         < INT    : Output Figure size (even number) >
optional : --compare            < BOOL   : Comparison with analytic NDF >
optional : --correlated         < BOOL   : Using the correlated masking term >
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

`plot_slope_distribution` usage :
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~bash
plot_slope_distribution :
required : --input              < STRING : PFM slope map or OBJ mesh >
required : --image-size         < INT    : Width of the slope map >
required : --histogram          < STRING : Output 2D slope histogram (in .pfm format) >
optional : --distrib            < STRING : Distribution header file (used for analytic comparison) >
optional : --out-distrib        < STRING : Output filename of the analytic distribution plot (in .pfm format) >
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

 `tekari_converter` usage :
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~bash
tekari_converter :
required : --header             < STRING : Header file (.txt)
required : --outdir             < STRING : Output directory >
requited : --name               < STRING : Output template name (ex: ggx_s025_512 without extension) >
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

# Acknowledgements
We modified the Spectrum class of the PBRT-V3 renderer provided by Pharr, Jakob and Humphreys.

**From:** *Pharr, M., Jakob, W., & Humphreys, G. (2016). Physically based rendering: From theory to implementation. Morgan Kaufmann.*

# License
This application is under MIT License and parts of the [PBRT-V3](https://pbrt.org/index.html) code is under BSD-v2 License.

This project also uses the following libraries :
- pre-build binaries of [embree](https://www.embree.org/index.html) which is licensed under Apache 2.0 License
- [tinyexr](https://github.com/syoyo/tinyexr) which is licensed under 3-Clause BSD
- [tinyobjloader](https://github.com/tinyobjloader/tinyobjloader) which is licensed under MIT License
- [stb](https://github.com/nothings/stb) image libraries (std_image.h and stb_image_write.h) which are licensed under Public Domain
