#ifndef ENGINE_S_LT_SOUND_H
#define ENGINE_S_LT_SOUND_H

#include "engine/cSystem.h"
#include "engine/uSoundSequence.h"
#include "engine/MtMatrix.h"
#include "engine/MtPropertyList.h"
#include "engine/MtSingleton.h"
#include "engine/Unk006911c4.h"

#include <math.h>
#include <string.h>

#include "engine/cResource.h"

class uModel;

// Where a property's label lacks the m, the member's name adds it; the names that no property gives are ours.
class sLtSound : public cSystem {
    MT_CLASS(sLtSound)
    MT_PLAIN_SINGLETON(sLtSound)

    class CategoryFilter : public MtObject {
        MT_CLASS(CategoryFilter)

        CategoryFilter() : mEnable(false), mType(0), mFreq(2000), mGain(0.0f), mQ(0.7f) {
        }
        virtual ~CategoryFilter();
        virtual void vf10(MtPropertyList* list);

        bool mEnable;
        u32 mType;
        u32 mFreq;
        f32 mGain;
        f32 mQ;
    };

    // The names of the members that no property gives are ours.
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

    // Where a request's sound is, or the one value it carries. The names are ours.
    struct RequestParam {
        MtFloat3 mPos;
        uModel* mpModel;
        s32 mJoint;
        void reset() {
            memset(this, 0, sizeof(*this));
        }
    };

    // The same block for a sequence's note. The names of the members are ours.
    struct NoteParam {
        f32 mVolume;
        f32 mPitch;
        u32 mProgram;  // the region above the program
        u32 mVelocity; // the pan and the category above the velocity
        u32 unk10;
    };

    // Something asked of the sound system, kept in a ring until it is run. The names are ours.
    struct Request {
        Request();
        void FUN_0068f62c();

        // What is asked for; mType says which of the two.
        union {
            cResource* mpSe;
            u32 mPriority; // a sequence's note
        };
        u32 mId;
        const void* mpOwner; // the object or the channel whose sound it is
        u8 mType;
        u32 mCommand;
        RequestParam mParam;
        u32 unk28;
        u32 unk2C;
        u8 unk30;
        cResource* mpSeRef;   // holds a reference to mpSe
        cResource* mpBankRef; // holds a reference to a note's bank
        u32 unk3C;
    };

    static const s32 REQUEST_COUNT = 64; // the size of the ring

    // The names of the members are ours.
    struct Listener {
        char unk00[0x10];
        MtMatrix mMatrix; // the listening matrix
        char unk50[0x40];
    };

    // A member function that the system probably runs for an object. The names are ours.
    struct Task {
        MtObject* mpObject;
        MtProperty::Func mpFunc;
    };

    static const u32 TASK_COUNT = 8;

    virtual ~sLtSound();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf1C();

    // The levels are kept as gains and read and written in decibels. The names of the two helpers are ours.
    static f32 toGain(f32 db) {
        return db <= -60.0f ? 0.0f : powf(10.0f, db * 0.05f);
    }
    static f32 toDecibels(f32 gain) {
        return gain <= 0.001f ? -60.0f : log10f(gain) * 20.0f;
    }
    // The master volumes' own two: they reach from -96 dB up to +6 dB, the most a master volume is kept at.
    static f32 toMasterGain(f32 db) {
        return db <= -96.0f ? 0.0f : powf(10.0f, db * 0.05f);
    }
    static f32 toMasterDecibels(f32 gain) {
        return gain == 0.0f ? -96.0f : log10f(gain) * 20.0f;
    }

    // The property functions.
    MtMatrix FUN_0068a610();
    void FUN_006894b4(const MtMatrix& value);
    MtMatrix FUN_0068a620();
    void FUN_0068a6f4(const MtMatrix& value);
    MtMatrix FUN_0068a630();
    void FUN_0068a6fc(const MtMatrix& value);
    MtMatrix FUN_0068a640();
    void FUN_0068a704(const MtMatrix& value);
    f32 FUN_0068ccec();
    void FUN_0068cdf4(f32 value);
    f32 FUN_0068c6f4();
    void FUN_0068c748(f32 value);
    f32 FUN_0068c7c8();
    void FUN_0068ca90(f32 value);
    f32 FUN_0068c818();
    void FUN_0068cb50(f32 value);
    f32 FUN_0068cd30();
    void FUN_0068ce74(f32 value);
    f32 FUN_0068cef4();
    void FUN_0068cf8c(f32 value);
    f32 FUN_0068cca8();
    void FUN_0068cd74(f32 value);
    s8 FUN_00687de4();
    void FUN_0068803c(bool value);
    cResource* FUN_0071d5fc() const;
    void FUN_00688108(cResource* value);
    cResource* FUN_0071d71c() const;
    void FUN_0068c664(cResource* value);
    cResource* FUN_006891f0();
    void FUN_0068923c(cResource* value);
    cResource* FUN_0068c80c();
    void FUN_0068cb10(cResource* value);
    void FUN_006891fc(cResource* value); // the same as FUN_0068cb10
    bool FUN_00687df0();
    void FUN_006880a4(bool value);
    bool FUN_0068bc00();
    void FUN_0068bc90(bool value);
    void FUN_00691ac8();
    void FUN_0068651c();
    bool FUN_00683544();
    void FUN_00683554(bool value);
    bool FUN_0068354c();
    void FUN_0068364c(bool value);
    u32 FUN_0071d5f0() const;
    void FUN_00688048(u32 value);

    void FUN_0068f400(u32 no, bool enable);
    // The listening matrix of a listener, and setting it.
    MtMatrix FUN_0071d684(u32 no) const;
    void FUN_006894bc(const MtMatrix& value, u32 no); // not written
    void FUN_0068c738(const MtMatrix& value);         // sets that of the listener mListenerNo
    // Takes the next free slot of the ring, or returns 0 if it is full. The name is ours.
    Request* takeRequest();
    // Adds a request to the ring, unless it is full.
    void FUN_00683558(cResource* se, u32 id, const void* owner, const void* param, u32 unk0, u32 type, u32 command,
                      u32 unk1, u32 unk2);
    // Probably removes a task that runs on the object. The function at 0068d00c; the name is ours.
    void removeTask(MtObject* object, void (MtObject::*task)());
    void FUN_006893a4(f32 value, bool arg); // not written

    // What the sound sequence calls; none of them is written. The owner of a sequence's sounds is a channel.
    static void FUN_0068a710(uSoundSequence* sequence, u32 time); // moves the sequence
    void FUN_0068aedc(uSoundSequence::Channel* channel, f32 volume);
    void FUN_0068c6a0(uSoundSequence::Channel* channel, f32 brightness);
    bool FUN_0068cbd0(MtObject* object, void (MtObject::*task)()); // probably adds a task
    void FUN_0068cf38(uSoundSequence::Channel* channel, f32 reverb);
    void FUN_00690f18(s32 note, uSoundSequence::Channel* channel); // stops a note, every one for -1
    void FUN_00691690(rLtSoundBank* bank, u32 program, u32 region, s32 pan, u32 priority,
                      uSoundSequence::Channel* channel, u32 velocity, u32 note, u32 category, f32 volume, f32 pitch);

    // Sound number id of se, for an owner: its pitch and its volume, stopping it, and three ways of starting it.
    void FUN_0068617c(cResource* se, u32 id, MtObject* owner, s32 pitch, u32 unk);
    void FUN_006880a8(cResource* se, u32 id, MtObject* owner, u32 unk, f32 volume);
    void FUN_0068f5c0(cResource* se, u32 id, MtObject* owner, u32 unk);
    void FUN_006917b8(cResource* se, u32 id, MtObject* owner, u32 unk0, u32 unk1);
    // Attached to a joint of a model.
    void FUN_00691824(cResource* se, u32 id, MtObject* owner, uModel* model, s32 joint, u32 unk0, u32 unk1);
    // At a position.
    void FUN_006918d8(cResource* se, u32 id, MtObject* owner, const MtVector3* pos, u32 unk0, u32 unk1);

    char unk14[0x7bc4];
    Request mRequest[REQUEST_COUNT];
    char unk8BD8[0x700];
    Unk00267658 mRequestLock;
    char unk92E4[0x44];
    Request* mpRequestRead;
    Request* mpRequestWrite;
    char unk9330[0x70];
    Reverb mReverb[2];
    f32 mTotalMasterVol; // the master volumes, as gains
    f32 mSeMasterVol;
    f32 mBgmMasterVol;
    f32 mEnvMasterVol;
    f32 mVoiceMasterVol;
    f32 mSystemMasterVol;
    f32 mEventMasterVol;
    char unk957C[0x4];
    Listener mListener[4];
    u32 mListenerNo;
    s8 mCorrectVolume;
    char unk97C5[0xb7];
    Unk00267658 mTaskLock; // the name is ours
    char unk9888[0x50c];
    u32 mFlangingTimer;
    char unk9D98[0x84];
    Task mTask[TASK_COUNT]; // the name is ours
    cResource* mpCurveSet;
    cResource* mpDirectionalSet;
    cResource* mpReverb;
    char unk9E88[0x188];
    cResource* mpCategoryFilter;
    char unkA014[0x1e4];
};

#endif
