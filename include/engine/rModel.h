#ifndef ENGINE_R_MODEL_H
#define ENGINE_R_MODEL_H

#include "engine/MtMatrix.h"
#include "engine/MtVector.h"
#include "engine/cResource.h"
#include <string.h>

namespace nDraw {
class Resource;
}

// What an rModel keeps for each of its materials: only the slot that makes a material to draw with is declared.
class Unk007192d0 : public MtObject {
  public:
    virtual nDraw::Resource* vf18();
};

class rModel : public cResource {
    MT_CLASS(rModel)

    rModel() : unkFC(0.0f) {
        mAttr = 16;
        unk68 = 0;
        unk6C = 0;
        unk60 = 0;
        unk74 = 0;
        unk70 = 0;
        unk88 = 0;
        unk8C = 0;
        unk90 = 0;
        unk64 = 0;
        unk84 = 0;
        unkA0 = 0;
        unkA4 = 0;
        unk9C = 0;
        unk7C = 0;
        unk94 = 0;
        unk98 = 0;
        unk204 = 0;
        unk200 = 0;
        unk208 = 0;
        unk78 = 0;
        unk80 = 0;
        memset(unk100, 0xff, sizeof(unk100));
        unk20C = true;
    }
    virtual ~rModel();
    virtual void vf10(MtPropertyList* list);
    virtual const char* vf1C() const {
        return "mod";
    }
    // Slots the vtable has; nothing is known of vf44.
    virtual Unk007192d0* vf40(u32 no); // unk204[no]
    virtual void vf44();
    void FUN_00618d64(); // releases what was loaded

    // A joint as the file describes it; only what is read is declared. The name is ours.
    struct JointInfo {
        u32 mNo : 8;
        u32 mParent : 8;
        u32 mSymmetry : 8;
        u32 unk00_24 : 8;
        u32 unk04;
        f32 mLength;
        MtFloat3 mOffset;
    };

    // A record of 0x1c bytes, one for each of unk80; only its first word is known to be read.
    struct Unk78 {
        u32 unk00;
        char unk04[0x18];
    };

    // A record of 0x20 bytes; only its first word is known to be read.
    struct Unk98 {
        u32 unk0;
        char unk4[0x1c];
    };

    JointInfo* unk60; // one for each joint
    u32 unk64;        // the number of joints
    MtMatrix* unk68;  // one for each joint
    u32 unk6C;
    u32 unk70;
    u32 unk74;
    Unk78* unk78;
    u32 unk7C;
    u32 unk80;
    u32 unk84; // the number of unk204
    u32 unk88;
    u32 unk8C;
    u32 unk90;
    u32 unk94; // the number of unk98
    Unk98* unk98;
    u32 unk9C;
    u32 unkA0;
    u32 unkA4;
    char unkA8[0x10];
    MtAABB unkB8;
    char unkD8[0x24];
    f32 unkFC;
    u8 unk100[256]; // the index of each joint number, 255 for none
    u32 unk200;
    Unk007192d0** unk204;
    u32 unk208;
    bool unk20C;
};

#endif
