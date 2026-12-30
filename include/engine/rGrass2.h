#ifndef ENGINE_R_GRASS2_H
#define ENGINE_R_GRASS2_H

#include "engine/MtVector.h"
#include "engine/XorShift128.h"
#include "engine/cResource.h"
#include "engine/nDrawBuffer.h"
#include "engine/rGrass.h"

class MtStream;
class Unk001de250;

// Eight settings of grass, of the kind rGrass has.
class rGrass2Setting : public cResource {
    MT_CLASS(rGrass2Setting)

    rGrass2Setting() {
        mAttr = 22;
    }
    virtual void vf10(MtPropertyList* list);
    virtual const char* vf1C() const {
        return "gr2s";
    }
    virtual bool vf2C(MtStream& stream);

    u32 unk60[2]; // nothing is known of these
    rGrass::cSetting mSettingList[8];
};

// The grass of a stage. The names of the members that are not properties are ours.
class rGrass2 : public cResource {
    MT_CLASS(rGrass2)

    // What the file starts with.
    struct Header {
        u32 mMagic;
        u16 mVersion;
        u8 unk06;
        u8 unk07;
    };

    // The memory of the parts of the grass, which comes from the grass's own allocator. The name is ours.
    struct PartMemory {
        static void* operator new(size_t size) throw() {
            return DTI.FUN_008048e0()->memAlloc(size, 16);
        }
        static void* operator new[](size_t size) throw() {
            return PartMemory::operator new(size);
        }
        static void operator delete(void* p) {
            rGrass2::operator delete(p);
        }
        static void operator delete[](void* p) {
            PartMemory::operator delete(p);
        }
    };

    // Probably one cell of the grass: a box and three pairs of numbers.
    struct Unk006573f4 {
        MtAABB mAABB;
        u32 unk20[3][2];
    };

    // Probably one of the pieces that a cluster is drawn from when it has no patch.
    struct Unk00658220 : PartMemory {
        Unk00658220();

        // The point of the triangle of unk00 that u and v give, and the triangle's normal.
        MtVector3 FUN_006580c4(f32 u, f32 v) const;
        MtVector3 FUN_00658164(f32 u, f32 v) const;

        MtFloat3 unk00[3];
        f64 unk28;
        u8 unk30[3][3];
        u8 unk39[3];
        u8 unk3C[3];
        u8 unk3F[3];
        f32 unk44[3];
        f32 unk50[3];
        u32 unk5C;
        u32 unk60;
    };

    // Probably a patch of grass: five by five cells and the vertices they share.
    class Unk00657ac0 : public PartMemory {
      public:
        Unk00657ac0();
        virtual ~Unk00657ac0();

        void FUN_006579e8(); // probably clears it

        u32 unk04;
        u32 unk08;
        u32 unk0C[3];
        bool unk18;
        u32 unk1C;
        Unk006573f4 mCells[5][5];
        u32 unk598;
        nDraw::VertexBuffer* mpVertexBuffer;
    };

    // Probably a cluster of grass.
    struct Unk00657fd8 : PartMemory {
        Unk00657fd8();
        ~Unk00657fd8();

        XorShift128 mRandom;
        MtAABB mAABB;
        Unk00658220* mpPieces;
        u32 mPieceCount;
        u32 unk38[3];
        f64 unk48;
        Unk006573f4 mCells[5][5];
        Unk00657ac0* mpPatch;
    };

    rGrass2() {
        mAttr = 18;
        mpClusters = 0;
        mDensity = 1.0f;
        mClusterSize = 5000.0f;
        for (u32 i = 0; i < 3; i++) {
            mpSetting[i] = 0;
        }
        mHeader.mMagic = 0x53524750; // "PGRS"
        mHeader.mVersion = 9;
        mHeader.unk07 = 3;
        mHeader.unk06 = 5;
        mMinThreshold = 0.1f;
        mMaxThreshold = 1.0f;
        mMinScale = 0.2f;
        mMaxScale = 1.0f;
        mAxisBlend = 1.0f;
        mAxisOffset = 0.0f;
        mChannelMask = 0xffffffff;
        mOnlineMode = false;
        unk6A = true;
        unk68 = false;
    }
    virtual void vf10(MtPropertyList* list);
    virtual ~rGrass2();
    virtual const char* vf1C() const {
        return "gr2";
    }
    virtual bool vf2C(MtStream& stream);
    virtual void vf40(); // a slot the vtable has; nothing is known of this function
    virtual void vf44();
    virtual MtVector4 vf48();

    rGrass2Setting* getSetting(u32 no) const { // the name is ours
        return mpSetting[no];
    }

    Header mHeader;
    bool unk68;
    bool mOnlineMode;
    bool unk6A;
    u32 mChannelMask;
    f32 mAxisBlend;
    f32 mAxisOffset;
    f32 mMinThreshold;
    f32 mMaxThreshold;
    f32 mMinScale;
    f32 mMaxScale;
    u32 mClusterCount;
    Unk00657fd8* mpClusters;
    f32 mClusterSize;
    f32 mDensity;
    MtAABB mAABB;
    rGrass2Setting* mpSetting[3];
};

#endif
