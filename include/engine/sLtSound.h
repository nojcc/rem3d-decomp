#ifndef ENGINE_S_LT_SOUND_H
#define ENGINE_S_LT_SOUND_H

#include "engine/cSystem.h"
#include "engine/uSoundSequence.h"
#include "engine/MtMatrix.h"
#include "engine/MtPropertyList.h"
#include "engine/MtSingleton.h"
#include "engine/Unk006911c4.h"

#include <math.h>

class cResource;
class uModel;

class sLtSound : public cSystem {
    MT_CLASS(sLtSound)
    MT_PLAIN_SINGLETON(sLtSound)

    class CategoryFilter : public MtObject {
        MT_CLASS(CategoryFilter)

        virtual ~CategoryFilter();
        virtual void vf10(MtPropertyList* list);

        bool mEnable;
        u32 mType;
        u32 mFreq;
        f32 mGain;
        f32 mQ;
    };

    class Reverb : public MtObject {
        MT_CLASS(Reverb)

        Reverb();
        virtual ~Reverb();
        virtual void vf10(MtPropertyList* list);

        void setDensity(f32 density);
        void setERLevel(f32 level);
        void setFRLevel(f32 level);
        void setRoomSize(f32 size);
        void FUN_0068f20c(f32 level); // sets the output level
        void setReverbTime(u32 time);
        void setHighDamping(f32 damping);
        void setReverbDelay(u32 delay);
        void setInitialDelay(u32 delay);
        void setEnable(bool enable);

        f32 getDensity() const;
        f32 getERLevel() const;
        f32 getFRLevel() const;
        f32 getRoomSize() const;
        u32 getReverbTime() const;
        f32 getHighDamping() const;
        f32 getOutputLevel() const;
        u32 getReverbDelay() const;
        u32 getInitialDelay() const;
        s8 isEnable() const;

        // Hands changed parameters to the effect.
        void applyParam() {
            mDirty = true;
            if (mEnable) {
                mEffect.sendParam(mParam);
                mDirty = false;
            }
        }

        Unk006911c4::Param mParam;
        f32 mOutputLevel;
        bool mDirty;
        s8 mEnable;
        Unk006911c4 mEffect;
        s32 mAuxBus;
    };

    virtual void vf10(MtPropertyList* list);

    // The levels are kept as gains and read and written in decibels. The names of the two helpers are ours.
    static f32 toGain(f32 db) {
        return db <= -60.0f ? 0.0f : powf(10.0f, db * 0.05f);
    }
    static f32 toDecibels(f32 gain) {
        return gain <= 0.001f ? -60.0f : log10f(gain) * 20.0f;
    }

    // The property functions.
    MtMatrix FUN_0068a610() const;
    void FUN_006894b4(const MtMatrix& value);
    MtMatrix FUN_0068a620() const;
    void FUN_0068a6f4(const MtMatrix& value);
    MtMatrix FUN_0068a630() const;
    void FUN_0068a6fc(const MtMatrix& value);
    MtMatrix FUN_0068a640() const;
    void FUN_0068a704(const MtMatrix& value);
    f32 FUN_0068ccec() const;
    void FUN_0068cdf4(f32 value);
    f32 FUN_0068c6f4() const;
    void FUN_0068c748(f32 value);
    f32 FUN_0068c7c8() const;
    void FUN_0068ca90(f32 value);
    f32 FUN_0068c818() const;
    void FUN_0068cb50(f32 value);
    f32 FUN_0068cd30() const;
    void FUN_0068ce74(f32 value);
    f32 FUN_0068cef4() const;
    void FUN_0068cf8c(f32 value);
    f32 FUN_0068cca8() const;
    void FUN_0068cd74(f32 value);
    bool FUN_00687de4() const;
    void FUN_0068803c(bool value);
    MtObject* FUN_0071d5fc() const;
    void FUN_00688108(MtObject* value);
    MtObject* FUN_0071d71c() const;
    void FUN_0068c664(MtObject* value);
    MtObject* FUN_006891f0() const;
    void FUN_0068923c(MtObject* value);
    MtObject* FUN_0068c80c() const;
    void FUN_0068cb10(MtObject* value);
    bool FUN_00687df0() const;
    void FUN_006880a4(bool value);
    bool FUN_0068bc00() const;
    void FUN_0068bc90(bool value);
    void FUN_00691ac8();
    void FUN_0068651c();
    bool FUN_00683544() const;
    void FUN_00683554(bool value);
    bool FUN_0068354c() const;
    void FUN_0068364c(bool value);
    u32 FUN_0071d5f0() const;
    void FUN_00688048(u32 value);

    void FUN_0068f400(u32 no, bool enable);
    // Probably removes a task that runs on the object.
    void FUN_0068d00c(MtObject* object, void (MtObject::*task)()); // not written
    void FUN_006893a4(f32 value, bool arg);                        // not written

    // What the sound sequence calls; none of them is written. The owner of a sequence's sounds is a channel.
    static void FUN_0068a710(uSoundSequence* sequence, u32 time); // moves the sequence
    void FUN_0068aedc(uSoundSequence::Channel* channel, f32 volume);
    void FUN_0068c6a0(uSoundSequence::Channel* channel, f32 brightness);
    void FUN_0068cbd0(MtObject* object, void (MtObject::*task)()); // probably adds a task
    void FUN_0068cf38(uSoundSequence::Channel* channel, f32 reverb);
    void FUN_00690f18(s32 note, uSoundSequence::Channel* channel); // stops a note, every one for -1
    void FUN_00691690(rLtSoundBank* bank, u32 program, u32 region, s32 pan, u32 priority,
                      uSoundSequence::Channel* channel, u32 velocity, u32 note, u32 category, f32 volume, f32 pitch);

    // Sound number id of se, for an owner: its pitch and its volume, stopping it, and three ways of starting it.
    void FUN_0068617c(cResource* se, u32 id, MtObject* owner, s32 pitch, u32 unk);  // not written
    void FUN_006880a8(cResource* se, u32 id, MtObject* owner, u32 unk, f32 volume); // not written
    void FUN_0068f5c0(cResource* se, u32 id, MtObject* owner, u32 unk);             // not written
    void FUN_006917b8(cResource* se, u32 id, MtObject* owner, u32 unk0, u32 unk1);  // not written
    // Attached to a joint of a model.
    void FUN_00691824(cResource* se, u32 id, MtObject* owner, uModel* model, s32 joint, u32 unk0,
                      u32 unk1); // not written
    // At a position.
    void FUN_006918d8(cResource* se, u32 id, MtObject* owner, const MtVector3* pos, u32 unk0,
                      u32 unk1); // not written

    char unk14[0x938c];
    Reverb mReverb[2];
    char unk9560[0xc98];
};

#endif
