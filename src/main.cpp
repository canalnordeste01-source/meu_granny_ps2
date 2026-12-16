#include "main.hpp"

#include <cstdio>

namespace GrannyPS2 {

GrannyGame::GrannyGame(Tyra::Engine* engine) : engine(engine) {}

void GrannyGame::init() {
    engine->renderer.setClearScreenColor(Tyra::Color(20, 22, 32));

    const char* modelPaths[] = {
        "res/models/House.obj",
        "mass:granny_ps2/res/models/House.obj",
        "cdrom0:RES/MODELS/HOUSE.OBJ;1"
    };

    for (const char* path : modelPaths) {
        if (loadSimpleObj(path, houseMesh)) {
            drawVerts = buildDrawVertices(houseMesh);
            houseLoaded = !drawVerts.empty();
            std::printf("[GrannyPS2] House.obj carregado de %s (vertices=%zu, faces=%zu)\n",
                        path, houseMesh.vertices.size(), drawVerts.size() / 3);
            break;
        }
    }

    if (!houseLoaded) {
        std::printf("[GrannyPS2] Falha ao carregar House.obj.\n");
    }
}

void GrannyGame::loop() {
    yaw += 0.008f;

    Tyra::M4x4 modelMat;
    modelMat.identity();
    modelMat.rotateY(yaw);
    modelMat.scale(Tyra::Vec4(0.08f, 0.08f, 0.08f));

    engine->renderer.beginFrame();

    if (houseLoaded && drawVerts.size() >= 3) {
        std::vector<Tyra::Renderer3DVertex> verts;
        verts.reserve(drawVerts.size());

        for (size_t i = 0; i < drawVerts.size(); ++i) {
            const Vec3f& v = drawVerts[i];
            Tyra::Renderer3DVertex tv;
            tv.position = Tyra::Vec4(v.x, v.y, v.z);
            tv.color = Tyra::Color(215, 215, 225);
            verts.push_back(tv);
        }

        Tyra::Renderer3DArgs args;
        args.count = verts.size();
        args.vertices = verts.data();
        args.model = &modelMat;
        args.camera = &camera;

        engine->renderer.renderer3D.usePipeline();
        engine->renderer.renderer3D.render(args);
    }

    engine->renderer.endFrame();
}

}  // namespace GrannyPS2

int main() {
    Tyra::Engine engine;
    GrannyPS2::GrannyGame game(&engine);
    engine.run(&game);
    return 0;
}
