#ifndef ENGINE_N_DRAW_SCENE_H
#define ENGINE_N_DRAW_SCENE_H

#include "engine/nDrawResource.h"

namespace nDraw {

class Texture;

// Only what written code reads is declared.
class Scene : public Resource {
    MT_CLASS(Scene)

    virtual ~Scene();

    u8 unk10[0xc4];
    Texture* unkD4; // probably what the scene is drawn into
    u8 unkD8[0x40];
};

} // namespace nDraw

#endif
