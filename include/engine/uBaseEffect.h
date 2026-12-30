#ifndef ENGINE_U_BASE_EFFECT_H
#define ENGINE_U_BASE_EFFECT_H

#include "engine/MtColor.h"
#include "engine/MtMatrix.h"
#include "engine/MtVector.h"
#include "engine/cPrimTagList.h"
#include "engine/rEffectList.h"
#include "engine/uCoord.h"

class cDraw;

// Tables of 4096 random numbers: any 32 bits, and from 0 to 1. Probably.
extern const u32 DAT_008b6588[];
extern const f32 DAT_008ba588[];

// The base of the effects. The members that uEffect declares as properties have the engine's names; the others are
// named after their offsets or have names of ours.
class uBaseEffect : public uCoord {
    MT_CLASS(uBaseEffect)

    // Eight values that the transparency is stored in; the names are ours.
    struct Unk180 {
        Unk180() {
            fill(1.0f);
        }
        // The value of a view, the first one's for a view past the eighth.
        f32 get(u32 no) const {
            const f32* values = unk00;
            return no < 8 ? values[no] : values[0];
        }
        void fill(f32 value) {
            for (u32 i = 0; i < 8; i++) {
                unk00[i] = value;
            }
        }
        f32 unk00[8];
    };

    uBaseEffect();
    virtual ~uBaseEffect();
    virtual void vf40(uCoord* parent, s32 no);
    virtual void vf48(); // arguments not known
    virtual const char* getName();
    virtual void vf50(uCoord* parent); // sets the parent
    virtual bool getSleepMode() const;
    virtual void setSleepMode(bool mode);
    virtual bool getRestartFlag() const;
    virtual void setRestartFlag(bool flag);
    virtual void setEffectList(rEffectList* list);
    virtual void vf68(); // probably lets the effect finish
    // The original has zero in the slot of vf6C: nothing is known of its body.
    virtual void vf6C();
    virtual void vf70(); // probably clears the effect
    virtual void vf74(); // probably stops the effect
    virtual void vf78(); // probably starts it again
    virtual void vf7C(); // works out mDeltaTimeRate
    virtual bool vf80();

    void setEndType(u32 type);
    // These set up the place of a new effect and what it hangs from, in different ways.
    void FUN_001d0e08(const MtQuaternion& quat, const MtVector3& pos, u32 order);
    void FUN_001d1044(const MtMatrix& mat, const MtVector3& scale, u32 order); // probably what scale is
    void FUN_001d18d8(const MtQuaternion& quat, uCoord* parent, s32 parentNo, const MtVector3& ofs, u32 order);
    // As FUN_001d18d8 and FUN_001d0e08 with no turn of their own, the axis type and the direction set after.
    void FUN_001d1800(const MtVector3& dir, uCoord* parent, s32 parentNo, const MtVector3& ofs, u32 order,
                      u32 axisType);
    void FUN_001d3e14(const MtVector3& dir, const MtVector3& pos, u32 order, u32 axisType);
    void setAxisType(u32 type);
    u32 FUN_001d13cc(u32 flags, u32* no);
    bool FUN_006be688(u32 view);  // probably whether the effect is out of a viewport's view
    void FUN_001d13c8(u32 value); // the setter of properties that cannot be set
    void setEventMode(bool mode);
    void setLoopFrame(u32 frame);
    void setNoFogMode(bool mode);
    rEffectList* getEffectList();
    void setBoundaryType(u32 type);
    void setCullingGroup(u32 group);
    void setFilterVolume(u32 volume);
    void setRelationType(u32 type);
    void setTransparency(f32 transparency);
    void setDeltaTimeCoef(f32 coef);
    void setSchedulerMode(bool mode);
    void setVBInvalidMode(bool mode);
    void setExclusionTrait(u32 trait);
    void setParticleVolume(u32 volume);
    void setLifeFrameVolume(u32 volume);
    void setTextureOmitMode(bool mode);
    void setTimerControlMode(bool mode);
    void setDir(const MtVector3& dir);
    void setOfs(const MtVector3& ofs);
    void setTimer(u32 timer);
    void FUN_001d3424(); // arguments not known; ends the effect
    bool FUN_001d3dbc(); // ends the effect the way mEndType says
    void setKillNo(u32 no);
    bool FUN_006be944(cDraw* context); // probably whether the effect is left out of this drawing
    // How the primitives of particles made from the record are drawn.
    u32 FUN_006be484(const rEffectList::ParticleParam* param) const;
    // The first words of a particle's primitive.
    static cPrimTagList::Tag::Head FUN_001d1788(u32 type, u32 flags, u32 value);
    // A colour from the pair, taken at random as mode says.
    MtColor FUN_001d142c(const MtColor* colors, u32 mode, u32* seed);

    u32 getEndType() const;
    u32 getAxisType() const;
    bool getEventMode() const;
    u32 getLoopFrame() const;
    bool getNoFogMode() const;
    u32 getBoundaryType() const;
    u32 getCullingGroup() const;
    u32 getFilterVolume() const;
    u32 getRelationType() const;
    f32 getTransparency() const;
    f32 getDeltaTimeCoef() const;
    bool getSchedulerMode() const;
    bool getVBInvalidMode() const;
    u32 getExclusionTrait() const;
    u32 getParticleVolume() const;
    u32 getLifeFrameVolume() const;
    bool getTextureOmitMode() const;
    bool getTimerControlMode() const;
    MtVector3 getDir() const;
    MtVector3 getOfs() const;
    u32 getTimer() const;
    u32 getKillNo() const;

    u32 mFlag; // bits 1 to 9 are the modes above; the others are not named
    rEffectList* mpEffectList;
    f32 mBaseFps;
    f32 mDeltaTimeRate;
    f32 mDeltaTimeCoef;
    f32 mTimeInterpolationRate;
    u32 unk108;
    u32 mTimer;
    u32 unk110_0 : 16;
    u32 mLoopFrame : 16;
    u32 mKillNo : 16;
    u32 mExclusionTrait : 8;
    u32 mAxisType : 4;
    u32 mRelationType : 4;
    u32 mEndType : 4;
    u32 mCullingGroup : 4;
    u32 mParticleVolume : 4;
    u32 mFilterVolume : 4;
    u32 mLifeFrameVolume : 4;
    u32 mBoundaryType : 4;
    u32 unk118_24 : 1;
    u32 unk118_25 : 1;
    u32 unk118_26 : 1;
    u32 unk118_27 : 1;
    u32 unk118_28 : 4;
    cUnit* unk11C; // uEffectEmitter stores itself here
    MtMatrix unk120;
    MtVector3 mOfs;
    MtVector3 mDir;
    Unk180 mTransparency;
};

#endif
