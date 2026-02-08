
#include <iostream>
#include <string>
#include <vector>
#include "scene.h"


// generate the output file name
std::string getOutputFileName(const std::string& inputName) {
    size_t lastSlash = inputName.find_last_of("/\\");
    std::string fileName = (lastSlash == std::string::npos) ? inputName : inputName.substr(lastSlash + 1);
    size_t lastDot = fileName.find_last_of('.');
    if (lastDot != std::string::npos) {
        fileName = fileName.substr(0, lastDot);
    }
    return "outputs/" + fileName + ".ppm";
}


int main (int argc, char* argv[]) {
    // check the command line input
    if (argc < 2) {
        std::cerr << "Error: No input file specified." << std::endl;
        exit(1); 
    }

    // get the input file name
    std::string inputFileName = argv[1];
    // get the output file name
    std::string outputFileName = getOutputFileName(inputFileName);

    // create the scene
    Scene scene;
    std::cout << "Reading scene file: " << inputFileName << std::endl;
    if (!scene.loadScene(inputFileName)) {
        std::cerr << "Abort rendering: Scene file parsing failed." << std::endl;
        exit(1); 
    }

    // scene rendering
    std::cout << "Successfully parsed!" << inputFileName << std::endl;
    std::cout << "Resolution: " << scene.width << "x" << scene.height << std::endl;
    std::cout << "Projection mode: " << (scene.isParallel ? "Parallel" : "Perspective") << std::endl;
    std::cout << "Rendering to: " << outputFileName << std::endl;
    scene.render(outputFileName);
    std::cout << "Rendering completed! Please check the generated PPM file." << outputFileName << std::endl;

}