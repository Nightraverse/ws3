/*
 * Workshop 1
 * Computer Graphics course
 * Dept of Computing Science, Umea University
 * Niclas Borlin, niclas.borlin@cs.umu.se
 *
 * Adapted from code by Stefan Johansson, stefanj@cs.umu.se
 */

#include <iostream>
#include <string>
#include <filesystem>
#include <unistd.h>
#include "openglwindow.h"
#include "shaderprogram.h"
#include "geometryrender.h"
#include "trimesh.h"
#include <glm/gtx/component_wise.hpp>
#include "transforms.h"

namespace fs = std::filesystem;

int main(int argc, const char *argv[])
{
    if (argc != 4) {
        std::cerr << "Usage: " << argv[0] << " <shader-directory> <model-directory> <model-file>\n"
                  << "Example: " << argv[0] << " workshop1/shaders workshop1/models square.obj\n";
        return 1;
    }

    const fs::path shaderDir = argv[1];

    std::error_code ec;   // the ec overloads return false instead of throwing
    if (!fs::is_directory(shaderDir, ec)) {
        std::cerr << "Error: '" << shaderDir.string()
                  << "' does not exist or is not a directory.\n";
        return 1;
    }
    
    const fs::path modelDir = argv[2];

    if (!fs::is_directory(modelDir, ec)) {
        std::cerr << "Error: '" << modelDir.string()
                  << "' does not exist or is not a directory.\n";
        return 1;
    }

    const fs::path modelFile = argv[3];
    const fs::path modelPath = modelDir / modelFile;
    
    if (!fs::is_regular_file(modelPath, ec)) {
        std::cerr << "Error: '" << modelPath.string()
                  << "' does not exist or is not a regular file.\n";
        return 1;
    }

    TriMesh obj;

    obj.load(modelPath, modelDir, false, true);

    glm::vec3 min = obj.minPt();
    glm::vec3 max = obj.maxPt();
    glm::vec3 sz = max - min;
    float largest = glm::compMax(sz);
    
    std::cout << glm::to_string(min) << std::endl;
    std::cout << glm::to_string(max) << std::endl;
    std::cout << glm::to_string(sz) << std::endl;
    std::cout << largest << std::endl;

    glm::mat4 S = scale(1 / largest);

    std::cout << std::fixed << std::setw(8) << std::setprecision(3) << S << std::endl;

    glm::mat4 T = translate(-min);
    
    std::cout << std::fixed << std::setw(8) << std::setprecision(3) << T << std::endl;

    //glm::mat4 M = translate(glm::vec3(-0.5f,-0.5f, 0))*S*T;
    glm::mat4 M = S*T;
    
    std::cout << std::fixed << std::setw(8) << std::setprecision(3) << M << std::endl;

    // Create the GLFW global context
    GlfwContext GLFW(true);

    std::cout << GLFW_version_string() << std::endl;

    GeometryRender win(GLFW, shaderDir, modelDir, "Test", 800, 600, true);
    try {
	win.initialize();
	//win.setGeometry(obj.getPositions(), obj.getNormals(), obj.getIndices());
	//win.sendGeometry();
	//win.setModelMatrix(M);
	//win.sendModelMatrix();
	// Set the background color to a light gray to see any
	// drawings of black primitives
	win.setBackgroundColor(glm::vec3(0.2, 0.2, 0.2));
	win.start();
    } catch (const std::exception& e) {
	// Well-behaved exception
        std::cerr << "Exception: what(): " << e.what() << std::endl;
	std::cout << "Abnormal exit." << std::endl;
	return EXIT_FAILURE;
    } catch (...) {
	// Ill-behaved exception
        std::cerr << "Caught unknown exception" << std::endl;
	std::cout << "Abnormal exit." << std::endl;
	return EXIT_FAILURE;
    }

    std::cout << "Normal exit." << std::endl;
    return EXIT_SUCCESS;
}
