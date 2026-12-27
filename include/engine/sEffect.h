#ifndef ENGINE_S_EFFECT_H
#define ENGINE_S_EFFECT_H

#include "engine/MtRect.h"
#include "engine/MtSingleton.h"
#include "engine/MtVector.h"
#include "engine/Unk00266520.h"
#include "engine/Unk0066de50.h"
#include "engine/cSystem.h"
#include "engine/cWind.h"

// The system of the effects. The members' names are the engine's where it declares them as properties.
class sEffect : public cSystem {
    MT_CLASS(sEffect)
  public:
    static sEffect* mpInstance; // the only one; unlike most such pointers, not volatile
    static sEffect* getInstance() {
        return mpInstance;
    }

    // A level of detail's distances: it fades from the first to the second. The names are ours.
    struct LodRange {
        f32 low;
        f32 high;
    };

    // A culling distance and its square. The names are ours.
    struct CullDist {
        f32 dist;
        f32 distSq;
    };

    // The motion blur filters. The names are ours, after the properties of the values.
    struct MBF {
        Unk00266520* mpUnit[8];
        u32 mType : 8;
        u32 mPass : 8;
        u32 mNum : 8;
        u32 mDrawMax : 8;
        u32 mDrawPriority;

        // Forgets the units from a slot on. The name is ours.
        void clear(u32 from) {
            for (s32 i = from; i < 8; i++) {
                mpUnit[i] = 0;
            }
        }
        void reset() {
            mType = 0;
            clear(0);
            mPass = 5;
            mNum = 16;
            mDrawMax = 1;
            if (mType == 0) {
                mDrawPriority = 30000;
            } else {
                mDrawPriority = 0;
            }
        }
        // Lets go of the units that have ended.
        void move() {
            for (u32 i = 0; i < 8; i++) {
                Unk00266520* unit = mpUnit[i];
                if (unit) {
                    if (!unit->cUnit::vf0C()) {
                        mpUnit[i] = 0;
                    } else if (unit->unk40 != 0) {
                        unit->unk40 = 0;
                    } else {
                        unit->vf3C();
                        mpUnit[i] = 0;
                    }
                }
            }
        }
        void draw(const u32* mask, u32 arg) {
            for (u32 i = 0; i < 8; i++) {
                if (mpUnit[i] && mpUnit[i]->getBeFlag() != 2 && mpUnit[i]->getBeFlag() != 1) {
                    mpUnit[i] = 0;
                }
                if ((*mask & (1 << i)) && mType == 0 && mpUnit[i]) {
                    mpUnit[i]->FUN_00266520(mask, arg);
                }
            }
        }
    };

    enum { LOD_HML, LOD_HMM, LOD_HHM, LOD_LMH, LOD_MMH, LOD_MHH, LOD_NUM };

    sEffect();
    virtual ~sEffect();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(); // sets the parameters to their first values
    virtual void vf1C(); // probably called once a frame
    virtual void vf20() {
    } // removed from every vtable in the image
    virtual void vf24() {
    } // removed from every vtable in the image
    virtual void vf28();
    virtual u32 vf2C() const {
        return 8;
    }
    virtual void vf30() {
    } // removed from every vtable in the image
    virtual void vf34() {
    } // removed from every vtable in the image
    virtual void vf38() {
    } // removed from every vtable in the image
    virtual u32 vf3C() const {
        return 30;
    }
    virtual u32 vf40() const {
        return 31;
    }
    virtual void vf44() {
    } // removed from every vtable in the image
    virtual void vf48() {
    } // removed from every vtable in the image
    virtual void vf4C() {
    } // removed from every vtable in the image
    virtual u32 vf50() const {
        return 30;
    }
    virtual u32 vf54() const {
        return 31;
    }
    virtual MtObject* vf58(); // probably makes a unit of the effects
    virtual void vf5C() {
    } // removed from every vtable in the image
    virtual void vf60() {
    } // removed from every vtable in the image

    void* FUN_0065e38c(u32 no, u32 size); // one of the temporary buffers, if size fits
    void FUN_0065e3b8(u32 num);           // the number of culling distances cannot be changed
    void setForceDir(const MtVector3& dir);
    void setForceVec(const MtVector3& vec);
    u32 FUN_0065e494(bool own); // a random number, from this system's generator if own
    void setKillNoMax(u32 no);
    void setKillNoMin(u32 no);
    void setForcePower(f32 power);
    void FUN_0065e56c(const MtRange& range);
    void FUN_0065e588(const MtRange& range);
    void FUN_0065e5a4(const MtRange& range);
    void FUN_0065e5c0(const MtRange& range);
    void FUN_0065e5dc(const MtRange& range);
    void FUN_0065e5f8(const MtRange& range);
    void FUN_0065f640(u32 no, f32 dist);
    void setEffectVolume(u32 volume);
    void FUN_0065f65c(const u32* mask, u32 arg);
    void FUN_0065f6e4(u32 num);
    void FUN_0065f6ec(u32 pass);
    void FUN_0065f6f4(bool draw);
    void FUN_0065f6fc(u32 max);
    void FUN_0065f704(u32 priority);
    f32 FUN_0065f954(); // the frame rate the effects run at
    u32 FUN_0065f97c(); // probably a new number for an effect
    void FUN_0066dcb4(u32 seed);

    MtVector3 getForceDir() const;
    MtVector3 getForceVec() const;
    u32 getKillNoMax() const;
    u32 getKillNoMin() const;
    f32 getForcePower() const;
    MtRange FUN_0071a8e8() const;
    MtRange FUN_0071a910() const;
    MtRange FUN_0071a938() const;
    MtRange FUN_0071a960() const;
    MtRange FUN_0071a988() const;
    MtRange FUN_0071a9b0() const;
    f32 FUN_0071a9d8(u32 no) const;
    u32 FUN_0071a9e4(u32 no, f32 dist) const; // probably the level of detail at a distance
    u32 getEffectVolume() const;
    u32 FUN_0071aa38() const;
    u32 FUN_0071aa40() const;
    u32 FUN_0071aa48() const;
    u32 FUN_0071aa68() const;
    s8 FUN_0071aa78() const;
    u32 FUN_0071aa80() const;
    u32 FUN_0071aa9c() const;

    u32 mRandomSeed;
    Unk0066de50 mRandom;
    f32 mEffectFps;
    bool mEffectFpsEnable;
    MtSize mDefaultScreenSize;
    u32 mDefaultSizeAdjustType;
    MtVector3 mForceVec;
    MtVector3 mForceDir;
    f32 mForcePower;
    u32 mFrameCount; // the name is ours
    void* mpTempBuff;
    u32 mTempBuffSize;
    s8 mOcclusionParticleDraw;
    u32 mEffectVolume;
    bool mWindMove;
    bool mWindDeltaTimeActive;
    f32 mWindDeltaTime;
    cWind mWind;
    u32 mKillNoMin : 16;
    u32 mKillNoMax : 16;
    LodRange mLodDist[LOD_NUM];
    u32 mDefaultLODType;
    u32 mExclusionTrait;
    u32 unk134; // the last number given to an effect
    bool mLifeRateCurveFlag;
    u32 mChildUnitLevel;
    CullDist mCullDist[8];
    MBF mMBF;
    f32 mLensFlareScale[8];
};

#endif
