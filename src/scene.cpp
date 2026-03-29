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
    Material currentMtl; // the material state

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
                float r, g, b, eta;
                if (!(ss >> r >> g >> b >> eta)) throw std::runtime_error("Format of the BKGCOLOR parameter is incorrect (needs \"bkgcolor (float)r (float)g (float)b (float)eta\").");
                if (r < 0.0f || r > 1.0f || g < 0.0f || g > 1.0f || b < 0.0f || b > 1.0f) throw std::runtime_error("Value of the BKGCOLOR parameter is invalid (needs 0.0 <= r, g, b <= 1.0).");
                if (eta < 0.0f) throw std::runtime_error("Value of the BKGCOLOR index of refraction (eta) is invalid (needs 0.0 <= eta).");
                bgColor.set(r, g, b);
                bgIOR = eta;
                hasBgColor = true;
            }
            else if (cmd == "parallel") {
                if (hasVfov) throw std::runtime_error("Already has \"vfov\", cannot be parallel.");
                if (!(ss >> parallelH)) throw std::runtime_error("Format of the PARALLEL parameter is incorrect (needs \"parallel (float)frustum_height\").");
                if (parallelH < Math::EPSILON) throw std::runtime_error("Parallel height cannot smaller than 0.");
                isParallel = true;
            }
            else if (cmd == "light") {
                float x, y, z, w, i;
                if (!(ss >> x >> y >> z >> w >> i)) throw std::runtime_error("Format of the LIGHT parameter is incorrect (needs \"light (float) x, y, z, w, i\").");
                if (std::abs(w - 0.0f) > Math::EPSILON && std::abs(w - 1.0f) > Math::EPSILON) throw std::runtime_error("LIGHT parameter 'w' must be 0 (directional) or 1 (point).");
                if (i < 0.0f || i > 1.0f) throw std::runtime_error("LIGHT parameter 'i' must be in the range of 0.0 - 1.0.");
                lights.push_back(Light(Point3(x, y, z), w, Color(i, i, i)));
            }
            else if (cmd == "attlight") {
                float x, y, z, w, i, c1, c2, c3;
                if (!(ss >> x >> y >> z >> w >> i >> c1 >> c2 >> c3)) throw std::runtime_error("Format of the ATTLIGHT parameter is incorrect (needs \"attlight (float) x, y, z, w, i, c1, c2, c3\").");
                if (std::abs(w - 0.0f) > Math::EPSILON && std::abs(w - 1.0f) > Math::EPSILON) throw std::runtime_error("ATTLIGHT parameter 'w' must be 0 (directional) or 1 (point).");
                if (i < 0.0f || i > 1.0f) throw std::runtime_error("ATTLIGHT parameter 'i' must be in the range of 0.0 - 1.0.");
                if (c1 < 0.0f || c2 < 0.0f || c3 < 0.0f) throw std::runtime_error("ATTLIGHT attenuation coefficients (c1, c2, c3) must be non-negative.");
                if ((c1 + c2 + c3) < Math::EPSILON) throw std::runtime_error("ATTLIGHT attenuation coefficients cannot all be zero.");
                lights.push_back(Light(Point3(x, y, z), w, Color(i, i, i), c1, c2, c3));
            }
            else if (cmd == "depthcueing") {
                float r, g, b, amin, amax, dmin, dmax;
                if (!(ss >> r >> g >> b >> amin >> amax >> dmin >> dmax)) throw std::runtime_error("Format of the DSEPTHCUEING parameter is incorrect (needs \"depthcueing (float) r, g, b, amin, amax, dmin, dmax\").");
                if (r < 0.0f || r > 1.0f || g < 0.0f || g > 1.0f || b < 0.0f || b > 1.0f) throw std::runtime_error("Value of the DSEPTHCUEING dcColor is invalid (needs 0.0 <= r, g, b <= 1.0).");
                if (amin < 0.0f || amin > 1.0f || amax < 0.0f || amax > 1.0f) throw std::runtime_error("DEPTHCUEING alpha values (amin, amax) must be between 0.0 and 1.0.");
                if (amax <= amin) throw std::runtime_error("DEPTHCUEING amax must be greater than amin.");
                if (dmin < 0.0f || dmax < 0.0f) throw std::runtime_error("DEPTHCUEING distance values (dmin, dmax) cannot be negative.");
                if (dmax <= dmin) throw std::runtime_error("DEPTHCUEING dmax must be greater than dmin.");
                this->dc.color = Color(r, g, b);
                this->dc.alphaMin = amin;
                this->dc.alphaMax = amax;
                this->dc.distMin = dmin;
                this->dc.distMax = dmax;
                this->dc.enabled = true;
            }
            else if (cmd == "mtlcolor") {
                float odr, odg, odb, osr, osg, osb, ka, kd, ks, n, alpha, eta;
                if (!(ss >> odr >> odg >> odb >> osr >> osg >> osb >> ka >> kd >> ks >> n >> alpha >> eta)) throw std::runtime_error("Format of the MTLCOLOR parameter is incorrect (needs \"mtlcolor (float)odr odg odb osr osg osb ka kd ks n alpha eta\").");
                if (odr < 0.0f || odr > 1.0f || odg < 0.0f || odg > 1.0f || odb < 0.0f || odb > 1.0f) throw std::runtime_error("Value of MTLCOLOR diffuseColor (Od) is invalid (needs 0.0 <= odr, odg, odb <= 1.0).");
                if (osr < 0.0f || osr > 1.0f || osg < 0.0f || osg > 1.0f || osb < 0.0f || osb > 1.0f) throw std::runtime_error("Value of MTLCOLOR specularColor (Os) is invalid (needs 0.0 <= osr, osg, osb <= 1.0).");
                if (ka < 0.0f || ka > 1.0f || kd < 0.0f || kd > 1.0f || ks < 0.0f || ks > 1.0f) throw std::runtime_error("Value of MTLCOLOR ka, kd, ks is invalid (needs 0.0 <= ka, kd, ks <= 1.0).");
                if (n < 0.0f) throw std::runtime_error("Value of MTLCOLOR shininess (n) is invalid (needs 0.0 <= n).");
                if (alpha < 0.0f || alpha > 1.0f) throw std::runtime_error("Value of MTLCOLOR opacity (alpha) is invalid (needs 0.0 <= alpha <= 1.0).");
                if (eta < 0.0f) throw std::runtime_error("Value of MTLCOLOR refraction (eta) is invalid (needs 0.0 <= eta).");
                currentMtl.diffuseColor = Color(odr, odg, odb);
                currentMtl.specularColor = Color(osr, osg, osb);
                currentMtl.ka = ka;
                currentMtl.kd = kd;
                currentMtl.ks = ks;
                currentMtl.n = n;
                currentMtl.alpha = alpha;
                currentMtl.eta = eta;
                hasMtlColor = true;
            }
            else if (cmd == "texture") {
                std::string textFile;
                if (!(ss >> textFile)) throw std::runtime_error("Format of the TEXTURE parameter is incorrect (needs \"texture (string)filename.ppm\" or \"texture none\").");
                if (textFile == "none") currentTexID = -1;
                else {
                    auto newTex = std::make_shared<Texture>();
                    newTex->load(textFile);
                    textureList.push_back(newTex);
                    currentTexID = static_cast<int>(textureList.size() - 1);
                }
            }
            else if (cmd == "bump") {
                std::string bumpFile;
                if (!(ss >> bumpFile)) throw std::runtime_error("Format of the BUMP parameter is incorrect (needs \"bump (string)filename.ppm\" or \"bump none\").");
                if (bumpFile == "none") currentNormalTexID = -1;
                else {
                    auto newNormal = std::make_shared<Texture>();
                    newNormal->load(bumpFile);
                    normalMapList.push_back(newNormal);
                    currentNormalTexID = static_cast<int>(normalMapList.size() - 1);
                }
            }
            else if (cmd == "indirect") {
                if (!(ss >> indirectSamples)) throw std::runtime_error("Format of INDIRECT is incorrect (needs \"indirect (int)samples\").");
                if (indirectSamples < 0) throw std::runtime_error("INDIRECT samples must be >= 0.");
            }
            else if (cmd == "v") {
                float x, y, z;
                if (!(ss >> x >> y >> z)) throw std::runtime_error("Invalid V format (needs v x y z).");
                vertices.push_back(Point3(x, y, z));
            }
            else if (cmd == "vt") {
                float u, v_coord;
                if (!(ss >> u >> v_coord)) throw std::runtime_error("Invalid V format (needs v x y z).");
                texCoords.push_back(Vector2(u, v_coord));
            }
            else if (cmd == "vn") {
                float nx, ny, nz;
                if (!(ss >> nx >> ny >> nz)) throw std::runtime_error("Invalid VN format (needs vn nx ny nz).");
                normals.push_back(Vector3(nx, ny, nz));
            }
            else if (cmd == "f") {
                if (!hasMtlColor) throw std::runtime_error("Face (Triangle): No material defined.");
                std::string t1, t2, t3, extra;
                if (!(ss >> t1 >> t2 >> t3)) throw std::runtime_error("Invalid F format (needs 3 vertex tokens).");
                if (ss >> extra) throw std::runtime_error("Polygons with more than 3 vertices are not supported (Triangles only).");
                int v_indices[3], vt_indices[3], vn_indices[3];
                parseFaceToken(t1, v_indices[0], vt_indices[0], vn_indices[0]);
                parseFaceToken(t2, v_indices[1], vt_indices[1], vn_indices[1]);
                parseFaceToken(t3, v_indices[2], vt_indices[2], vn_indices[2]);
                objects.push_back(std::make_unique<Triangle>(v_indices, vt_indices, vn_indices, vertices, texCoords, normals, currentMtl, currentTexID, currentNormalTexID));
            }
            else if (cmd == "sphere") {
                if (!hasMtlColor) throw std::runtime_error("Sphere: Not previously declared mtlcolor");
                Point3 ctr;
                float r;
                if (!(ss >> ctr.x >> ctr.y >> ctr.z >> r)) throw std::runtime_error("Format of the SPHERE parameter is incorrect (needs \"sphere (float)center.x (float)center.y (float)center.z (float)radius\").");
                if (r < Math::EPSILON) throw std::runtime_error("Radius cannot smaller than 0.");
                objects.push_back(std::make_unique<Sphere>(ctr, r, currentMtl, currentTexID, currentNormalTexID));
            }
            else if (cmd == "ellipsoid") {
                if (!hasMtlColor) throw std::runtime_error("Ellipsoid: Not previously declared mtlcolor");
                Point3 ctr;
                float rx, ry, rz;
                if (!(ss >> ctr.x >> ctr.y >> ctr.z >> rx >> ry >> rz)) throw std::runtime_error("Format of the ELLIPSOID parameter is incorrect (needs \"ellipsoid (float)center.x (float)center.y (float)center.z (float)x-axis-radius (float)y-axis-radius (float)z-axis-radius\").");
                if (rx < Math::EPSILON || ry < Math::EPSILON || rz < Math::EPSILON) throw std::runtime_error("Radii cannot smaller than 0.");
                objects.push_back(std::make_unique<Ellipsoid>(ctr, rx, ry, rz, currentMtl));
            }
            else if (cmd == "cylinder") {
                if (!hasMtlColor) throw std::runtime_error("Cylinder: Not previously declared mtlcolor");
                Point3 ctr;
                float radius, length;
                Vector3 dir;
                if (!(ss >> ctr.x >> ctr.y >> ctr.z >> dir.x >> dir.y >> dir.z >> radius >> length)) throw std::runtime_error("Format of the CYLINDER parameter is incorrect (needs \"cylinder (float)center.x (float)center.y (float)center.z (float)direction.x (float)direction.y (float)direction.z (float)radius (float)length\").");
                if (radius < Math::EPSILON || length < Math::EPSILON) throw std::runtime_error("Radius and Length cannot smaller than 0.");
                if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) throw std::runtime_error("Direction cannot be (0, 0, 0).");
                objects.push_back(std::make_unique<Cylinder>(ctr, radius, length, dir, currentMtl));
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
                objects.push_back(std::make_unique<Cone>(ctr, angle, height, dir, currentMtl));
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

Color Scene::shadeRay(const Ray& ray, const HitRecord& rec, int depth, float currentIOR) {
    Color diffuseComponent(0, 0, 0);
    Color specularComponent(0, 0, 0);
    Color indirectComponent(0, 0, 0);

    Color Od;
    if (rec.textureID >= 0 && rec.textureID < (int)textureList.size()) {
        // texture color fully replace the diffuseColor
        Od = textureList[rec.textureID]->sample(rec.uv.x, rec.uv.y);
    }
    else {
        // if no texture, use the material's diffuseColor
        Od = rec.mtl.diffuseColor;
    }

    Vector3 N;
    if (rec.normalTexID >= 0 && rec.normalTexID < (int)normalMapList.size()) {
        // sample the normal map
        Color nc = normalMapList[rec.normalTexID]->sample(rec.uv.x, rec.uv.y);

        // map RGB [0, 1] to Tangent space [-1, 1]
        float tx = 2.0f * nc.r - 1.0f;
        float ty = 2.0f * nc.g - 1.0f;
        float tz = 2.0f * nc.b - 1.0f;

        // TBN
        N = (rec.tangent * tx + rec.bitangent * ty + rec.normal * tz).normalize();
    }
    else {
        N = rec.normal;
    }

    // Determine whether the ray is entering or exiting the surface using the frontFace flag.
    // rec.normal always faces the incoming ray (pre-flipped in intersect).
    // entering is only used to select the correct IOR pair.
    bool entering = rec.frontFace;
    // hitNormal always faces the incoming ray for all shading and geometric calculations.
    Vector3 hitNormal = N;
    float cosThetaI = std::max(0.0f, -ray.direction.dot(N));

    float n1 = currentIOR;
    float n2 = entering ? rec.mtl.eta : bgIOR;

    Color ambient = Od * rec.mtl.ka;  // init the final color to the ambient color.
    Vector3 viewVec = ray.origin - rec.p;
    // Guard against zero-length view vector (can occur for near-grazing refracted rays
    // inside thin transparent objects where ray origin and hit point are very close)
    if (viewVec.length() < Math::EPSILON) return ambient.clamp();
    Vector3 V = viewVec.normalize();

    for (const auto& light : lights) {
        Vector3 L;
        float distToLight;

        if (light.w == 0) { // directional light source
            L = (light.position * -1.0f).normalize();
            distToLight = Math::INF;
        }
        else {              // point light source
            Vector3 lightVec = light.position - rec.p;
            distToLight = lightVec.length();
            L = (lightVec).normalize();
        }

        // shadows
        Point3 shadowOrigin = rec.p + hitNormal * 0.001f;  // prevent self-intersections
        Ray shadowRay(shadowOrigin, L);
        float shadowFactor = 1.0f;
        HitRecord sRec;

        for (const auto& obj : objects) {
            sRec.t = distToLight;
            if (obj->intersect(shadowRay, sRec)) {
                shadowFactor *= (1.0f - sRec.mtl.alpha);
                if (shadowFactor <= 0.0f) break;
            }
        }

        if (shadowFactor > 0) {
            float nDotL = std::max(0.0f, hitNormal.dot(L));
            float attenuation = light.getAttenuation(distToLight) * shadowFactor;
            
            // Diffuse Component: I * Od * kd * (N dot L)
            diffuseComponent += light.i * Od * (rec.mtl.kd * nDotL * attenuation);

            // Specular Component: I * Os * ks * (N dot H)^n
            // Guard against zero-length H (occurs when L == -V, i.e. light behind viewer)
            Vector3 HVec = L + V;
            if (HVec.length() >= Math::EPSILON) {
                Vector3 H = HVec.normalize();
                float nDotH = std::max(0.0f, hitNormal.dot(H));
                specularComponent += light.i * rec.mtl.specularColor * (rec.mtl.ks * std::pow(nDotH, rec.mtl.n) * attenuation);
            }
        }
    }

    // get the final color
    Color localColor = ambient + diffuseComponent + specularComponent;

    // Reflection and Refraction
    Color reflectColor(0, 0, 0);
    Color refractColor(0, 0, 0);
    float fresnelR = 1.0f;  // default total reflection weight

    // Schlick's Approximation
    float r0 = std::pow((n1 - n2) / (n1 + n2), 2);
    fresnelR = r0 + (1.0f - r0) * std::pow(1.0f - cosThetaI, 5);

    // Recursive reflection
    if (rec.mtl.ks > 0 && depth < MAX_DEPTH) {
        Vector3 R = (ray.direction - hitNormal * 2.0f * ray.direction.dot(hitNormal)).normalize();
        reflectColor = traceRay(Ray(rec.p + hitNormal * 0.001f, R), depth + 1, n1);
    }

    // Recursive refraction (only when opacity alpha<1)
    if (rec.mtl.alpha < 1.0f && depth < MAX_DEPTH) {
        float etaRatio = n1 / n2;
        float sin2ThetaT = etaRatio * etaRatio * (1.0f - cosThetaI * cosThetaI);

        if (sin2ThetaT <= 1.0f) { // Check for total reflection
            Vector3 T = (ray.direction * etaRatio + hitNormal * (etaRatio * cosThetaI - std::sqrt(1.0f - sin2ThetaT))).normalize();
            Color incomingRefractColor = traceRay(Ray(rec.p - hitNormal * 0.001f, T), depth + 1, n2);  // T_lambda

            // Beer's Law
            if (!entering) {
                float t = rec.t;
                float ar = 1.0f - rec.mtl.diffuseColor.r;
                float ag = 1.0f - rec.mtl.diffuseColor.g;
                float ab = 1.0f - rec.mtl.diffuseColor.b;

                refractColor.r = std::exp(-ar * t) * incomingRefractColor.r;
                refractColor.g = std::exp(-ag * t) * incomingRefractColor.g;
                refractColor.b = std::exp(-ab * t) * incomingRefractColor.b;
            }
            else {
                refractColor = incomingRefractColor;
            }
        }
        else {
            fresnelR = 1.0f; // Total reflection occurs, with reflection weight set to 1
        }
    }

    // According to the Schlick approximation and transparency mixing results
    Color recursiveColor;
    if (rec.mtl.alpha < 1.0f) {
        // Transparent object: Reflection and refraction are assigned according to Fresnel weights
        recursiveColor = reflectColor * fresnelR + refractColor * (1.0f - fresnelR);
    }
    else {
        // Opaque object: reflection weighted by Fresnel reflectance (eta=1 gives ~0 at normal incidence)
        recursiveColor = reflectColor * fresnelR;
    }

    if (indirectSamples > 0 && depth == 0 && rec.mtl.kd > 0) {
        Vector3 Nt = hitNormal; 
        Vector3 helper = (std::abs(Nt.x) > 0.9f) ? Vector3(0, 1, 0) : Vector3(1, 0, 0);
        Vector3 tangent = Nt.cross(helper).normalize();
        Vector3 bitangent = Nt.cross(tangent);

        Color accumulatedColor(0, 0, 0);
        for (int s = 0; s < indirectSamples; ++s) {
            float r1 = (float)rand() / RAND_MAX;
            float r2 = (float)rand() / RAND_MAX;
            float phi = 2.0f * Math::PI * r1;
            float r = std::sqrt(r2);
            float x = r * std::cos(phi);
            float y = r * std::sin(phi);
            float z = std::sqrt(1.0f - r2);

            Vector3 sampleDir = (tangent * x + bitangent * y + Nt * z).normalize();

            accumulatedColor += traceRay(Ray(rec.p + hitNormal * 0.001f, sampleDir), depth + 1, currentIOR);
        }
        indirectComponent = accumulatedColor * (1.0f / (float)indirectSamples) * (Od * rec.mtl.kd);
    }

    Color finalColor = localColor + recursiveColor + indirectComponent;

    // Depth Cueing
    if (dc.enabled) {
        float dist = (ray.origin - rec.p).length();
        float alpha;
        if (dist <= dc.distMin) alpha = dc.alphaMax;
        else if (dist >= dc.distMax) alpha = dc.alphaMin;
        else {
            alpha = dc.alphaMin + (dc.alphaMax - dc.alphaMin) * (dc.distMax - dist) / (dc.distMax - dc.distMin);
        }
        finalColor = finalColor * alpha + dc.color * (1.0f - alpha);
    }
    return finalColor.clamp();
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
            
            Color finalPixelColor = traceRay(ray, 0, bgIOR);

            // write in the pixel
            outFile << finalPixelColor.getIntR() << " "
                    << finalPixelColor.getIntG() << " "
                    << finalPixelColor.getIntB() << "\n";
        }
    }
    outFile.close();
}


void Scene::parseFaceToken(const std::string& token, int& v, int& vt, int& vn) {
    v = vt = vn = -1; // default to -1 (none)

    try {
        size_t firstSlash = token.find('/');
        if (firstSlash == std::string::npos) {
            // case: v
            v = std::stoi(token) - 1;
        }
        else {
            // case: v/...
            v = std::stoi(token.substr(0, firstSlash)) - 1;

            size_t secondSlash = token.find('/', firstSlash + 1);
            if (secondSlash == std::string::npos) {
                // case: v/vt
                std::string vtStr = token.substr(firstSlash + 1);
                if (!vtStr.empty()) vt = std::stoi(vtStr) - 1;
            }
            else {
                if (secondSlash == firstSlash + 1) {
                    // case: v//vn
                    std::string vnStr = token.substr(secondSlash + 1);
                    if (!vnStr.empty()) vn = std::stoi(vnStr) - 1;
                }
                else {
                    // case: v/vt/vn
                    std::string vtStr = token.substr(firstSlash + 1, secondSlash - firstSlash - 1);
                    std::string vnStr = token.substr(secondSlash + 1);
                    if (!vtStr.empty()) vt = std::stoi(vtStr) - 1;
                    if (!vnStr.empty()) vn = std::stoi(vnStr) - 1;
                }
            }
        }
    }
    catch (...) {
        throw std::runtime_error("Invalid format in face token: " + token);
    }

    // boundary check
    if (v < 0 || v >= (int)vertices.size()) throw std::runtime_error("Vertex index out of range in face:" + token);
    if (vt != -1 && (vt < 0 || vt >= (int)texCoords.size())) throw std::runtime_error("Texture coordinate index out of range in face: " + token);
    if (vn != -1 && (vn < 0 || vn >= (int)normals.size())) throw std::runtime_error("Normal index out of range in face: " + token);
}


Color Scene::traceRay(const Ray& ray, int depth, float currentIOR) {
    if (depth >= MAX_DEPTH) return Color(0, 0, 0);

    HitRecord rec;
    for (const auto& obj : objects) {
        obj->intersect(ray, rec);
    }

    if (rec.hit) {
        return shadeRay(ray, rec, depth, currentIOR);
    }
    return bgColor;
}