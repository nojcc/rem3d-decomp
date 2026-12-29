#ifndef ENGINE_U_EFFECT_2D_H
#define ENGINE_U_EFFECT_2D_H

#include "engine/MtColor.h"
#include "engine/MtFloat2.h"
#include "engine/cDraw.h"
#include "engine/nDrawResource.h"
#include "engine/rEffect2D.h"
#include "engine/uCoord.h"

class cPrim;

// The parameters of a particle that FUN_006ae6a8 reads; which field depends on the particle's type.
struct Unk006ae6a8 {
    struct Info {
        u32 kind : 4;
        u32 unk4 : 4;
        u32 num : 8;
        u32 unk16 : 16;
    };

    char unk00[0x50];
    Info unk50;
    char unk54[0xc4];
    u32 unk118;
    char unk11C[0x54];
    Info unk170;
};

// What vf74 and vf78 work on. The names are ours.
struct Unk006ae7f0 { // probably a particle's parameters
    char unk00[0x60];
    MtFloat2 mPos;
};

struct Unk006ae860 { // probably a particle
    char unk00[0xc];
    u32 unk0C_0 : 17;
    u32 mPosNo : 1; // which of mPos vf78 writes
    u32 unk0C_18 : 14;
    char unk10[0x20];
    MtFloat2 mPos[2];
};

struct Unk006ae7f0_Offset {
    MtFloat2 unk00;
    MtFloat2 unk08;
};

// A unit that plays a flat effect. The members' names are the engine's where it declares them as properties.
class uEffect2D : public uCoord {
    MT_CLASS(uEffect2D)

    // One of the effect's generators; the class's name is ours, after mGeneratorNum.
    class Generator {
      public:
        void FUN_00303a50();
        void FUN_003055d0();
        void FUN_00311304();
        // Probably draws; the arguments are the context, its primitives, the alpha, zero and a temporary buffer.
        void FUN_00310d78(cDraw* context, cPrim* primitives, s32 alpha, u32 arg, void* buffer);

        char unk00[0x8c];
        u32 unk8C_0 : 31;
        u32 unk8C_31 : 1;
        char unk90[0x60];
    };

    // The bits of mFlags; the names are after the properties that read them.
    enum {
        FLAG_SLEEP = 0x2,
        FLAG_SCHEDULER = 0x4,
        FLAG_EVENT = 0x8,
        FLAG_RESTART = 0x10,
        FLAG_TIMER_CONTROL = 0x100,
        FLAG_WORLD_POS = 0x200,
        FLAG_NO_FILE = 0x4000
    };

    uEffect2D();
    virtual ~uEffect2D();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18() {
    }
    virtual void vf20();
    virtual void vf24();
    virtual void vf2C(cDraw* context); // probably draws
    virtual bool vf30(MtSphere* sphere);
    virtual const char* getName();
    virtual void vf48();
    // vf54 to vf60 are read and written as the properties SleepMode and RestartFlag.
    virtual void vf50(uCoord* parent); // sets the parent
    virtual bool vf54() const;
    virtual void vf58(bool on);
    virtual bool vf5C() const;
    virtual void vf60(bool on);
    virtual bool vf64();
    virtual bool vf68(); // false when the effect is over
    virtual void vf6C(); // lets the generators go
    virtual void vf70() {
    }
    // Probably places a particle where it is born, and moves it with that place.
    virtual void vf74(const Unk006ae7f0* param, Unk006ae860* particle, Unk006ae7f0_Offset* offset, const MtFloat2& pos,
                      const MtFloat2& arg4);
    virtual bool vf78(const Unk006ae7f0* param, Unk006ae860* particle, const Unk006ae7f0_Offset* offset);
    virtual bool vf7C(cDraw* context) const; // probably whether it is drawn the other way

    rEffect2D* FUN_006abf48();
    void FUN_006abf54(rEffect2D* effect);
    void FUN_006abf50(u32 value); // does nothing: the setter of properties that are only read
    bool FUN_00720988() const;
    void FUN_006ae484(bool on);
    bool FUN_007207cc() const;
    void FUN_006ac7c8(bool on);
    bool FUN_007209d4() const;
    void FUN_006ae7d4(bool on);
    bool FUN_0072085c() const;
    void FUN_006ae400(bool on);
    f32 FUN_0072086c() const;
    void FUN_006ae47c(f32 coef);
    u32 FUN_00720a38() const;
    void FUN_006aed08(u32 timer);
    u32 FUN_007207e8() const;
    void FUN_006ac804(u32 frame);
    u32 FUN_007207dc() const;
    void FUN_006ac7e0(u32 frame);
    u32 FUN_00720804() const;
    void FUN_006ac830(u32 frame);
    void FUN_006aecb0();
    void FUN_006aed18();
    void FUN_006aeb0c();
    void FUN_006ac844();
    void FUN_006ac038(cDraw* context);      // probably draws to a texture first
    s32 FUN_00720874(cDraw* context) const; // the alpha, faded by the distance to the camera
    static u32 FUN_006ae6a8(u32 type, const Unk006ae6a8* param);
    static u32 FUN_006ae768(u32 type);
    static u32 FUN_006ae7a0(u32 type);
    static u32 FUN_006ae374(u32 type);
    u32 FUN_00720a40() const;
    void FUN_006af11c(u32 no);
    u32 FUN_007207bc() const;
    void FUN_006abf00(u32 type);
    u32 FUN_007209a0() const;
    void FUN_006ae4a4(u32 type);
    bool FUN_00720844(u32 no) const;
    void FUN_006ae3dc(bool on, u32 no);
    bool FUN_007209b0(u32 no) const;
    void FUN_006ae744(bool on, u32 no);
    u32 FUN_00720810() const;
    u32 FUN_00720838() const;
    u32 FUN_007209c8() const;
    u32 FUN_007209e4() const;
    u32 FUN_00720998() const;
    void FUN_006ae49c(u32 alpha);
    bool FUN_006aebec(); // ends the effect as mEndType says; true to end the unit

    // Stops the effect, and ends the unit unless the scheduler keeps it. The name is ours.
    void end() {
        mFlags &= ~0x20;
        if (mFlags & FLAG_SCHEDULER) {
            vf58(true);
        } else {
            vf3C();
        }
    }
    // Lets the effect's file and drawing resources go. The name is ours.
    void release() {
        if (mpEffect2D) {
            mpEffect2D->FUN_00697960();
            mpEffect2D = 0;
        }
        if (unk150) {
            unk150->FUN_006024dc();
            unk150 = 0;
        }
        if (unk154) {
            unk154->FUN_006024dc();
            unk154 = 0;
        }
        if (unk158) {
            unk158->FUN_006024dc();
            unk158 = 0;
        }
        if (unk15C) {
            unk15C->FUN_006024dc();
            unk15C = 0;
        }
    }

    u32 mFlags : 16;
    u32 unkF2 : 8;
    u32 unkF3 : 8;
    f32 mBaseFps;
    f32 mDeltaTimeCoef;
    u32 mTimer;
    f32 mTimeInterpolationRate;
    u32 unk104;
    u32 unk108;
    u32 mDrawPriority;
    u32 unk110 : 16;
    u32 mLoopFrame : 16;
    u32 mLifeFrame : 16;
    u32 mWaitFrame : 16;
    u32 mGeneratorNum : 16;
    u32 mGeneratorMoveNum : 16;
    u32 mGeneratorBuffSize;
    Generator* mpGenerator;
    rEffect2D* mpEffect2D;
    u32 mGroupFlag;
    u32 mMaterialFlag;
    MtFloat2 mScreenPos;
    u32 mKillNo : 16;
    u32 unk138_16 : 4;
    u32 mEndType : 4;
    u32 mSizeAdjustType : 4;
    u32 unk138_28 : 1;
    u32 unk138_29 : 1;
    u32 unk138_30 : 2;
    f32 mEffectScale;
    MtColor mRTBaseMapColor;
    MtColor mRTNormalMapColor;
    u32 mRTMaskMapAlpha;
    f32 mAlphaRate;
    nDraw::Resource* unk150;
    nDraw::Resource* unk154;
    nDraw::Resource* unk158;
    nDraw::Resource* unk15C;
};

#endif
