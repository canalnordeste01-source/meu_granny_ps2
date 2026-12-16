#pragma once

#include <tyra>
#include <vector>
#include "obj_loader.hpp"

namespace GrannyPS2 {

class GrannyGame final : public Tyra::Game {
public:
    explicit GrannyGame(Tyra::Engine* engine);
    ~GrannyGame() override = default;

    void init() override;
    void loop() override;

private:
    Tyra::Engine* engine;
    SimpleObjMesh houseMesh;
    std::vector<Vec3f> drawVerts;
    Tyra::Camera camera{Tyra::Vec4(0.0f, 2.0f, -12.0f), Tyra::Vec4(0.0f, 1.0f, 0.0f)};
    float yaw = 0.0f;
    bool houseLoaded = false;
};

}  // namespace GrannyPS2
