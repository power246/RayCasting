# C++ Ray Tracer

## Describtion
A ray tracker based on C++ implementation, supporting intersection operations for multiple geometric prototypes, two projection modes (perspective and parallel), and a robust scene file parsing system.


## Features
- **Multiple geometries support:**
    - Sphere
    - Ellipsoid (axis aligned ellipsoid)
    - Cylinder
    - Cone
- **Camera system:**
    - Perspective Projection
    - Parallel Projection
- **Robust parser:**
    - Support # inline comments.
    - Material color management based on state machine.
    - Supports out of order command input and has basic error checking capabilities.


## Project Structure
```
.  
├── include/          # header file (.h)
├── src/              # Source Files (.cpp)
├── inputs/           # scene description file
├── outputs/          # generated image (.ppm)
├── build/            # build files after compilation
│   ├── obj/          # object files
│   ├── raytracer1a   # executable file
├── Makefile
└── README.md  
```


## Compile and Execute
### Compile
Simply run `make` in the root directory to generate the executable file `build/raytracer1a`:
``` bash
make
```

### Run
You need to specify the input file name (which should be placed in the `inputs/` folder). The rendered results will be automatically saved to the `outputs/` folder and will retain the same name as the input file:
``` bash
./build/raytracer1a inputs/your_scene_name.txt
```

### Clean up
`clean` will clear the contents of the entire `build/` folder
``` bash
make clean
```


## Input file format
The scene file is parsed line by line, and supports the following keywords:
### Scene settings:
| Keyword | Parameter | Description |
| --- | --- | --- |
| `imsize` | width  height | Image resolution (pixels) |
| `eye` | x y z | Camera position |
| `viewdir` | vdir<sub>x</sub>  vdir<sub>y</sub>  vdir<sub>z</sub> | The central viewing direction |
| `updir` | up<sub>x</sub>  up<sub>y</sub>  up<sub>z</sub> | The 'up' direction | 
| `bkgcolor` |  r g b | A single solid ‘background’ color (scale from 0-1) | 
| `vfov` | fov<sub>v</sub> | The vertical field of view (in degrees; if `parallel` is set, do not set this) | 
| `parallel` | frustum_height | Height of parallel projection (if `vfov` is set, do not set this) | 
| `mtlcolor` | r g b | A current ‘material’ color (scale from 0-1; must be defined before any Geometric Objects) |

### Geometric objects settings:
| Keyword | Parameter | Description |
| --- | --- | --- |
| `sphere` | c<sub>x</sub> c<sub>y</sub>  c<sub>z</sub> r | center point (c<sub>x</sub>, c<sub>y</sub>, c<sub>z</sub>) and radius r | 
| `ellipsoid` | c<sub>x</sub> c<sub>y</sub> c<sub>z</sub> r<sub>x</sub> r<sub>y</sub> r<sub>z</sub> | center point (c<sub>x</sub>, c<sub>y</sub>, c<sub>z</sub>) and radii r<sub>x</sub>, r<sub>y</sub>, r<sub>z</sub> |
| `cylinder` | c<sub>x</sub> c<sub>y</sub> c<sub>z</sub> d<sub>x</sub> d<sub>y</sub> d<sub>z</sub> radius length | (c<sub>x</sub>, c<sub>y</sub>, c<sub>z</sub>) represents the center of the base of the cylinder; (d<sub>x</sub>, d<sub>y</sub>, d<sub>z</sub>) defines the direction of the cylinder; radius defines the cylinder's radius; length defines the total length of the cylinder. | 
| `cone` | c<sub>x</sub> c<sub>y</sub> c<sub>z</sub> d<sub>x</sub> d<sub>y</sub> d<sub>z</sub> angle height | (c<sub>x</sub>, c<sub>y</sub>, c<sub>z</sub>) denotes the location of the tip of the cone; (d<sub>x</sub>, d<sub>y</sub>, d<sub>z</sub>) defines the direction of the central axis of the cone; angle defines the angle between the surface of the cone and its central axis; height defines the total height of the cone. | 


## Example Scene Design
Inside `inputs/test.txt`:
```
# Basic Settings
imsize 800 600
eye 0 5 15
viewdir 0 -0.3 -1
updir 0 1 0
vfov 45
bkgcolor 0.1 0.1 0.15

# A flattened purple ellipsoid (left)
mtlcolor 0.7 0.3 0.9
ellipsoid -5 0 0 1.5 0.8 1.5

# An upright deep blue cylinder (center)
mtlcolor 0.1 0.4 0.8
cylinder 0 -2 -5  0 1 0  1.2 6.0

# A golden cone with its vertex pointing upwards (right)
mtlcolor 0.9 0.7 0.1
cone 5 -2 0  0 1 0  25.0 5.0

# A white ball in the distance, it should look smaller than it should be
mtlcolor 1.0 1.0 1.0
sphere 0 -10 -20 2.0
```


## Coordinate system description:
This system uses a **right-handed coordinate system**:
- **Forward:** -Z-axis direction
- **Backward:** +Z-axis direction (pointing towards the observer)
- **Right:** +X axis direction
- **Up:** +Y axis direction


## Author
**Name:** Guohao (Paul) Liao  
**Email:** liao0238@umn.edu
