# Discrete Standard Retro-Reflective Target Identifier (Di.S.R.R.T. ID)

An initial attempt at performing target identification and center point locating for retro-reflective targets used in discrete standard target photogrammetry.

Also my final project for University of Colorado's CSPB 2270 Data Structures course.

## Video Review

To see a (very long, feel free to watch on double speed) video detailing the larger ideas of how this program works, feel free to check out the video link below!

https://youtu.be/VaYcnd6Jflw

## Disclosure

Generative AI was utilized to help develop simulated_targets.png along with assistance in understanding OpenCV usage and adapting the CMakeLists.txt file.  All items involving planning and developing the quad tree data structure and method surrounding its usage are entirely my own creation.

## Installation

This tool was built within University of Colorado's online programming environment.  The CMakeList.txt file provided within the repository is a copy of other similar files provided within the homeworks.  While the repo should function within another instance of CU's CSEL and simply running CMake in the proper directory, further steps will likely need to be taken to allow the program to function in other locations.

Aside from that, the only two requirements for utilizing this program would be the two following items:

- c++17
- OpenCV 4.5.4

While other versions of the two items above are likely compatible, this is what the program was built with.

## Usage

For a demonstration of the program, complie the code and run `build/run_app` from the repo's base directory which executes main.cpp.  This provides the analysis of targets within the four images also stores within the repo.  To run analysis on a different image, place the desired image within the appropriate directory and run `image_analysis(img_name)` within `main.cpp`'s `main()` function with the string `img_name` as the name of the file.  Ensure the directory you run the program from contains the image you want to analyze.  For example...

```c++

std::string img_name = "my_image.png";

image_analysis(img_name);

```

## Explination of Code

The following steps act as a general overview of how the program functions:

1) An image is loaded into memory as an OpenCV Matrix object
    - The image is imported in grayscale meaning all pixel values are a single integer from 0 to 255 (no overlayed matrixes to provide RGB colors)
2) That image along with details regarding target search limits are passed in a constructor to create an `Image` object from `gs_img_org.h`
    - `smallest_quad`: the smallest dimension (either vertically or horizontally) a subsection or 'quad' of the image can be in pixels
    - `largest_range`: the largest acceptable range between the brightest and dimmest pixel within a quad
    - `dim_max`: the dimmest value accepted to be considered a local maxima (indicating that a target is present)
3) The constructor also creates a quad tree node that gathers/stores the dimensions and pixel brightness details of the image (the root node)
    - The pixel brightness details are the brightest pixel, dimmest pixel, and the range between those two values
4) Next, the quad tree is built by splitting the image (represented by the root node) into quadrants, storing the dimensions and brightness details of that region in a quad node and setting those nodes to be the children of the root node.  This process then repeats with each of the created nodes until the stop conditions are reached as detailed in step 2 above.
5) Once the tree is fully built, it is searched recursively for quad leaf nodes that are at least as bright as `dim_max` and stored in a list
6) With the list of possible target nodes, neighboring quad nodes are combined into a single node (to correct situations where the further splitting of an image passed straight through a target)
7) Finally, with the list of identified targets completed, the center points of those target nodes are printed to the terminal for the user to review
