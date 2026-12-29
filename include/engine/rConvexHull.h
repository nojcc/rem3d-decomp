#ifndef ENGINE_R_CONVEX_HULL_H
#define ENGINE_R_CONVEX_HULL_H

#include "engine/MtGeometry.h"
#include "engine/MtStream.h"
#include "engine/cResource.h"

// A convex hull loaded from a file. The names of the members are ours.
class rConvexHull : public cResource {
    MT_CLASS(rConvexHull)

    rConvexHull() {
        mAttr = 0x16;
        mMagic = 0x4c5548; // "HUL"
        mVersion = 2;
        unk68 = 0;
        unk6C = 0;
        unk78 = 0;
        unk70 = 0;
        unk74 = 0;
        mBox.max = DAT_008edab0;
        mBox.min = DAT_008edab0;
        mSphere.pos.x = DAT_008edab0.x;
        mSphere.pos.y = DAT_008edab0.y;
        mSphere.pos.z = DAT_008edab0.z;
        mSphere.r = 0.0f;
        vf3C();
    }
    virtual ~rConvexHull();
    virtual void vf10(MtPropertyList* list);
    virtual const char* getExt() const {
        return "hul";
    }
    virtual bool vf2C(MtStream& stream);
    // vf30 to vf38 are removed from the image's vtable.
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C(); // frees what was loaded

    // What the file holds, in its order; the names of these members are ours. unk6C is probably the hull's unk68
    // vertices: each has in unk70 the number of its neighbours, and their indices in unk78, which has room for unk74
    // of them a vertex.
    u32 mMagic;
    u8 mVersion;
    u32 unk68;
    MtVector3* unk6C;
    u32* unk70;
    u32 unk74;
    u32* unk78;
    MtAABB mBox;
    MtSphere mSphere;
};

#endif
