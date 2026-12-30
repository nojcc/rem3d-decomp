#ifndef ENGINE_S_CAMERA_H
#define ENGINE_S_CAMERA_H

#include "engine/MtColor.h"
#include "engine/MtMath.h"
#include "engine/MtVector.h"
#include "engine/cSystem.h"

class uCamera;
struct MtSphere;

// The system of the cameras. Only the members used are declared, and a vector that its constructor makes.
class sCamera : public cSystem {
    MT_CLASS(sCamera)

    class Viewport : public MtObject {
        MT_CLASS(Viewport)

        // Probably sets the depth of field, keeping each value at or above its least. It has no address: the name is
        // ours.
        void setDepth(f32 range, f32 level) {
            unk188 = MtMax(1.0f, range);
            unk18C = MtMax(0.00001f, level);
        }

        uCamera* mpCamera;
        char unk08[0x180];
        f32 unk188;
        f32 unk18C;
        char unk190[8];
    };

    // The system, once it has been made. The name is ours.
    static sCamera* getInstance();

    // It has no address: the name is ours.
    Viewport& getViewport(u32 no) {
        return mViewport[no];
    }

    // Probably whether a box, or a sphere, is in the view of a viewport's camera.
    bool FUN_00659a70(u8 view, const MtAABB& box);
    bool FUN_00659b64(u8 view, const MtSphere& sphere);
    // A point of the world with unkD18 added; probably where it is drawn.
    MtVector3 FUN_0065a144(const MtVector3& pos);

    char unk14[0x14];
    Viewport mViewport[8];
    char unkCE8[0x24];
    MtColor unkD0C;
    char unkD10[8];
    MtVector3 unkD18;
    char unkD28[0x64];
    // The members end here, at 0xd8c: the first member of a derived class fills the padding up to sizeof.
};

extern sCamera* DAT_008be7a8;

inline sCamera* sCamera::getInstance() {
    return DAT_008be7a8;
}

extern u32 DAT_008aba40; // probably the number of the viewport drawn now, in its low byte

#endif
