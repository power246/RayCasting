#include "scene.h"
#include "constants.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>


bool Scene::loadScene(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: cannot open the file " << filename << std::endl;
        return false;
    }

    std::string line;
    Color currentMtlColor(1.0, 1.0, 1.0); // the default material color

    // flag to trace the params
    bool hasEye = false, hasViewDir = false, hasUpDir = false, hasVfov = false, hasImSize = false, hasBgColor = false, hasMtlColor = false;

    while (std::getline(file, line)) {
        // handle comments: remove '#' and all subsequent content
        size_t commentPos = line.find('#');
        if (commentPos != std::string::npos) {
            line = line.substr(0, commentPos);
        }

        // trim blank characters and skip empty lines
        std::stringstream ss(line);
        std::string cmd;
        if (!(ss >> cmd)) continue;

        // get the command
        try {
            if (cmd == "eye") {
                if (!(ss >> eye.x >> eye.y >> eye.z)) throw std::runtime_error("Format of the EYE parameter is incorrect (needs \"eye (float)x (float)y (float)z\").");
                hasEye = true;
            }
            else if (cmd == "viewdir") {
                if (!(ss >> viewdir.x >> viewdir.y >> viewdir.z)) throw std::runtime_error("Format of the VIEWDIR parameter is incorrect (needs \"viewdir (float)x (float)y (float)z\").");
                if (viewdir.x == 0.0f && viewdir.y == 0.0f && viewdir.z == 0.0f) throw std::runtime_error("VIEWDIR cannot be (0, 0, 0).");
                if (hasUpDir && std::abs(viewdir.dot(updir)) > 1.0f - Math::EPSILON) throw std::runtime_error("VIEWDIR cannot be parallel to UPDIR.");
                hasViewDir = true;
            }
            else if (cmd == "updir") {
                if (!(ss >> updir.x >> updir.y >> updir.z)) throw std::runtime_error("Format of the UPDIR parameter is incorrect (needs \"updir (float)x (float)y (float)z\").");
                if (updir.x == 0.0f && updir.y == 0.0f && updir.z == 0.0f) throw std::runtime_error("UPDIR cannot be (0, 0, 0).");
                if (hasViewDir && std::abs(viewdir.dot(updir)) > 1.0f - Math::EPSILON) throw std::runtime_error("UPDIR cannot be parallel to VIEWDIR.");
                hasUpDir = true;
            }
            else if (cmd == "vfov") {
                if (isParallel) throw std::runtime_error("Already has \"parallel\", cannot be perspective.");
                if (!(ss >> vfov)) throw std::runtime_error("Format of the VFOV parameter is incorrect (needs \"vfov (float)fov\").");
                if (vfov < 10.0f || vfov > 120.0f) throw std::runtime_error("VFOV must be in 10 to 120 degrees");
                hasVfov = true;
            }
            else if (cmd == "imsize") {
                if (!(ss >> width >> height)) throw std::runtime_error("Format of the IMSIZE parameter is incorrect (needs \"imsize (int)width (int)height\").)");
                if (width < 1 || height < 1) throw std::runtime_error("Width or Height cannot be smaller than 1.");
                hasImSize = true;
            }
            else if (cmd == "bkgcolor") {
                float r, g, b;
                if (!(ss >> r >> g >> b)) throw std::runtime_error("Format of the BKGCOLOR parameter is incorrect (needs \"bkgcolor (flaot)r (flaot)g (flaot)b\").");
                if (r < 0.0f || r > 1.0f || g < 0.0f || g > 1.0f || b < 0.0f || b > 1.0f) throw std::runtime_error("Format of the BKGCOLOR parameter is incorrect (needs 0.0 <= r, g, b <= 1.0).");
                bgColor.set(r, g, b);
                hasBgColor = true;
            }
            else if (cmd == "parallel") {
                if (hasVfov) throw std::runtime_error("Already has \"vfov\", cannot be parallel.");
                if (!(ss >> parallelH)) throw std::runtime_error("Format of the PARALLEL parameter is incorrect (needs \"parallel (float)frustum_height\").");
                if (parallelH < Math::EPSILON) throw std::runtime_error("Parallel height cannot smaller than 0.");
                isParallel = true;
            }
            else if (cmd == "mtlcolor") {
                float r, g, b;
                if (!(ss >> r >> g >> b)) throw std::runtime_error("Format of the MTLCOLOR parameter is incorrect (needs \"mtlcolor (flaot)r (flaot)g (flaot)b\").");
                if (r < 0.0f || r > 1.0f || g < 0.0f || g > 1.0f || b < 0.0f || b > 1.0f) throw std::runtime_error("Format of the MTLCOLOR parameter is incorrect (needs 0.0 <= r, g, b <= 1.0).");
                currentMtlColor.set(r, g, b);
                hasMtlColor = true;
            }
            else if (cmd == "sphere") {
                if (!hasMtlColor) throw std::runtime_error("Sphere: Not previously declared mtlcolor");
                Point3 ctr;
                float r;
                if (!(ss >> ctr.x >> ctr.y >> ctr.z >> r)) throw std::runtime_error("Format of the SPHERE parameter is incorrect (needs \"sphere (float)center.x (float)center.y (float)center.z (float)radius\").");
                if (r < Math::EPSILON) throw std::runtime_error("Radius cannot smaller than 0.");
                objects.push_back(std::make_unique<Sphere>(ctr, r, currentMtlColor));
            }
            else if (cmd == "ellipsoid") {
                if (!hasMtlColor) throw std::runtime_error("Ellipsoid: Not previously declared mtlcolor");
                Point3 ctr;
                float rx, ry, rz;
                if (!(ss >> ctr.x >> ctr.y >> ctr.z >> rx >> ry >> rz)) throw std::runtime_error("Format of the ELLIPSOID parameter is incorrect (needs \"ellipsoid (float)center.x (float)center.y (float)center.z (float)x-axis-radius (float)y-axis-radius (float)z-axis-radius\").");
                if (rx < Math::EPSILON || ry < Math::EPSILON || rz < Math::EPSILON) throw std::runtime_error("Radii cannot smaller than 0.");
                objects.push_back(std::make_unique<Ellipsoid>(ctr, rx, ry, rz, currentMtlColor));
            }
            else if (cmd == "cylinder") {
                if (!hasMtlColor) throw std::runtime_error("Cylinder: Not previously declared mtlcolor");
                Point3 ctr;
                float radius, length;
                Vector3 dir;
                if (!(ss >> ctr.x >> ctr.y >> ctr.z >> dir.x >> dir.y >> dir.z >> radius >> length)) throw std::runtime_error("Format of the CYLINDER parameter is incorrect (needs \"cylinder (float)center.x (float)center.y (float)center.z (float)direction.x (float)direction.y (float)direction.z (float)radius (float)length\").");
                if (radius < Math::EPSILON || length < Math::EPSILON) throw std::runtime_error("Radius and Length cannot smaller than 0.");
                if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) throw std::runtime_error("Direction cannot be (0, 0, 0).");
                objects.push_back(std::make_unique<Cylinder>(ctr, radius, length, dir, currentMtlColor));
            }
            else if (cmd == "cone") {
                if (!hasMtlColor) throw std::runtime_error("Cone: Not previously declared mtlcolor");
                Point3 ctr;
                float angle, height;
                Vector3 dir;
                if (!(ss >> ctr.x >> ctr.y >> ctr.z >> dir.x >> dir.y >> dir.z >> angle >> height)) throw std::runtime_error("Format of the CONE parameter is incorrect (needs \"cone (float)center.x (float)center.y (float)center.z (float)direction.x (float)direction.y (float)direction.z (float)angle-in-degree (float)height\").");
                if (angle < Math::EPSILON || height < Math::EPSILON) throw std::runtime_error("Angle and Height cannot smaller than 0.");
                if (angle >= 90.0f) throw std::runtime_error("Angle cannot equal or larger than 90 degrees.");
                if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) throw std::runtime_error("Direction cannot be (0, 0, 0).");
                objects.push_back(std::make_unique<Cone>(ctr, angle, height, dir, currentMtlColor));
            }
            // can add more command here
            else {
                std::cerr << "Warning: Unknown command: \"" << line << "\", skipped." <<std::endl;
            }
        } catch (const std::exception& e) {
            std::cerr << "Error (line content: " << line << ") : " << e.what() <<std::endl;
            return false;
        }
    }

    // check the params
    if (!hasEye || !hasViewDir || !hasUpDir || !hasImSize || !hasBgColor) {
        std::cerr << "Error: Incomplete scene definition! Missing eye, viewdir, updir, imsize, or bkgcolor." <<std::endl;
        return false;
    }
    if (!(hasVfov != isParallel)) {
        std::cerr << "Error: Incomplete scene definition! Missing one of vfov or parallel." << std::endl;
        return false;
    }

    // set up the camera
    if (isParallel) {
        camera.setupParallel(eye, viewdir, updir, parallelH, width, height);
    } else {
        camera.setupPerspective(eye, viewdir, updir, vfov, width, height);
    }
    return true;
}



void Scene::render(const std::string& outputName) {
    std::ofstream outFile(outputName);
    if (!outFile.is_open()) {
        std::cerr << "Error: Cannot create the output file: " << outputName << std::endl;
        exit(1); 
    }

    // write in the header
    outFile << "P3\n";
    outFile << width << " " << height << "\n";
    outFile << "255\n";

    // iterate every pixel (from left up corner)
    for (int j = 0; j < height; ++j) {
        for (int i = 0; i < width; ++i) {
            Ray ray = camera.getRay(i, j);
            HitRecord rec(bgColor);  // default backgrond color
            // iterate all the objects to find the closest intersection point
            for (const auto& obj : objects) {
                obj->intersect(ray, rec);
            }
            // write in the pixel
            outFile << rec.color.getR() << " "
                    << rec.color.getG() << " "
                    << rec.color.getB() << "\n";
        }
    }
    outFile.close();
}
