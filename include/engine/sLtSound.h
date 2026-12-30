#ifndef ENGINE_S_LT_SOUND_H
#define ENGINE_S_LT_SOUND_H

#include "engine/cSystem.h"
#include "engine/uSoundSequence.h"
#include "engine/MtMatrix.h"
#include "engine/MtVector.h"
#include "engine/MtAllocator.h"
#include "engine/MtPropertyList.h"
#include "engine/MtSingleton.h"
#include "engine/MtThread.h"
#include "engine/Unk006911c4.h"
#include "engine/rLtSoundSource.h"
#include "sdk/snd.h"
#include "sdk/svc.h"

#include <math.h>
#include <string.h>

#include "engine/cResource.h"

class uModel;

// Probably functions of the sound library.
void FUN_00326398();
void FUN_00326a74();
void FUN_003a4d30();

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

        f32 getFreq() const {
            return mFreq;
        }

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

        // Takes the effect off its bus and frees what it holds. The name is ours.
        void shutDown() {
            mEffect.detach();
            DTI.FUN_008048e0()->memFree(mEffect.unk30);
            DTI.FUN_008048e0()->memFree(mEffect.unk38);
            DTI.FUN_008048e0()->memFree(mEffect.unk3C);
            DTI.FUN_008048e0()->memFree(mEffect.unk54);
        }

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
        // Probably places the sound at a joint of a model. The name is ours.
        inline void setJoint(uModel* model, s32 joint);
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

    // The same block for a request that carries one number. The names are ours.
    struct ValueParam {
        s32 mValue;
        char unk4[0x10];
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

    // The same for a streamed sound, in a ring of its own. The names are ours.
    struct StreamRequest {
        StreamRequest();
        void clear() {
            mpSe = 0;
            mId = 0;
            mpOwner = 0;
            mType = 0;
            mCommand = 0;
            unk30 = 0;
            mParam.reset();
            releaseResource(mpSeRef);
        }

        cResource* mpSe;
        u32 mId;
        MtObject* mpOwner; // the object whose sound it is
        u8 mType;
        u32 mCommand;
        RequestParam mParam;
        u32 unk28;
        u32 unk2C;
        u8 unk30;
        cResource* mpSeRef; // holds a reference to mpSe
    };

    static const s32 STREAM_REQUEST_COUNT = 32;

    // Probably what a change of a setting keeps: what is asked for and how long it takes. The type and its names are
    // ours.
    struct Change {
        Change() : mValue(-1), mRequested(false), mTime(0.0f), unkC(0.0f), unk10(0) {
        }
        s32 mValue;
        bool mRequested;
        f32 mTime; // probably
        f32 unkC;
        u32 unk10;
    };

    // What the settings of a reverb and of a category filter start with. The type and its names are ours.
    struct SettingTarget {
        static const u32 KIND_REVERB = 0;
        static const u32 KIND_FILTER = 1;

        u32 mKind;
        u32 mIndex; // which of the reverbs or of the category filters
    };

    // Probably one state of a reverb. The type and its names are ours.
    struct ReverbSetting : public SettingTarget {
        void reset() {
            mKind = KIND_REVERB;
            mEnable = 0;
            mIndex = 0;
            mOutputLevel = 0.0f;
            mParam.reset();
        }

        s8 mEnable;
        f32 mOutputLevel;
        Unk006911c4::Param mParam;
    };

    // Probably a change of a reverb that is asked for. Named after its constructor.
    struct Unk00686c60 {
        Unk00686c60();
        virtual ~Unk00686c60();
        void FUN_006867a4(); // sets the two settings to their first values
        void set(u32 value, u32 time) {
            mChange.mValue = value;
            mChange.mTime = time;
            mChange.mRequested = true;
        }

        Change mChange;
        u32 unk18; // probably the bus it is for
        ReverbSetting unk1C;
        ReverbSetting unk4C;
        Unk006911c4::Param unk7C;
        // The same eight as fractions, probably while a change moves them.
        f32 unk9C;
        f32 unkA0;
        f32 unkA4;
        f32 unkA8;
        f32 unkAC;
        f32 unkB0;
        f32 unkB4;
        f32 unkB8;
        f32 unkBC;
        f32 unkC0;
    };

    static const u32 REVERB_COUNT = 2;

    // The reverb settings and the changes asked for. The type and its names are ours.
    struct ReverbControl {
        ~ReverbControl() {
            releaseResource(mpReverb);
        }

        void change(u32 value, u32 bus, u32 time) {
            if (mpReverb && bus < REVERB_COUNT) {
                mChange[bus].set(value, time);
            }
        }

        ReverbControl() : mpReverb(0) {
            mChange[1].unk18 = 1; // probably the bus each is for
            mChange[0].unk18 = 0;
        }

        cResource* mpReverb;
        Unk00686c60 mChange[REVERB_COUNT];
    };

    // A filter on one of the library's voices. Named after its constructor; the names in it are ours.
    struct Unk0068a1dc {
        enum Type {
            TYPE_ONE_POLE,
            TYPE_PEAKING,
            TYPE_LOW_SHELF,
            TYPE_HIGH_PASS,
            TYPE_HIGH_SHELF,
            TYPE_LOW_PASS,
        };

        struct Setting {
            bool mOn;
            u32 mType;
            u32 mFrequency; // in hertz
            f32 mGain;      // in decibels
            f32 mQ;

            // The values a setting starts from. The name is ours.
            void reset() {
                mOn = false;
                mType = 0;
                mFrequency = 2000;
                mGain = 0.0f;
                mQ = 0.7f;
            }
        };

        Unk0068a1dc();
        void FUN_00689d18(const Setting& setting); // takes the setting and gives the voice its coefficients
        // The coefficients of a second-order filter, before they are divided by a0.
        void FUN_00689f98(f32 a0, f32 a1, f32 a2, f32 b0, f32 b1, f32 b2);
        void FUN_0068a044(f32 omega); // a high shelf
        void FUN_0068a110(f32 omega); // a low shelf

        // Gives the voice what has changed. The name is ours.
        void update() {
            if (mpVoice && mChanged) {
                FUN_00689d18(mAsked);
                mChanged = false;
            }
        }

        bool mChanged;  // the names of this one and the next are ours
        Setting mAsked; // what mSetting is to be
        Setting mSetting;
        SndVoice* mpVoice;
    };

    // One playing sound; the two kinds below derive from it. The types and the names are ours.
    struct Voice {
        static const s32 PRIORITY = 128; // the names of the two are ours
        static const s32 STREAM_PRIORITY = 0x7fff;

        Voice() {
            unk1F0 = PRIORITY;
            mpSndVoice[0] = 0;
            mpSndVoice[1] = 0;
            mpSource = 0;
            mSndVoiceNum = 0;
            unk1FC_2 = 0;
        }
        virtual ~Voice() {
            releaseResource(mpSource);
        }
        virtual void vf08(); // nothing is known of it
        virtual void vf0C(); // probably stops it
        virtual void vf10(); // not written
        virtual void vf14(); // frees the library's voices it has

        void FUN_0068dbb8(); // probably works out the volumes and sends them to the library's voices; not written
        void FUN_0068e100(); // probably sets what both kinds share to its first values; not written
        void FUN_0068da8c(); // hands the filter of mFilterOn and the three values after it to the voices' filters
        void FUN_0068e318(); // probably goes on after a pause
        void pause() {       // the name is ours
            mState = 2;
            setSndState(2);
            unkF4 = FUN_00271744();
        }

        // Does what was last asked of it. The name is ours.
        void applyRequest() {
            switch (mRequested) {
                case 1:
                    vf08();
                    break;
                case 3:
                    if (mState == 1) {
                        pause();
                        break;
                    }
                    // a sound that does not play is stopped instead
                case 2:
                    vf0C();
                    break;
                case 4:
                    FUN_0068e318();
                    break;
            }
            mRequested = 0;
        }

        static const u32 PAUSE_UNK4 = 4; // two reasons for a pause; nothing is known of them, and the names are ours
        static const u32 PAUSE_UNK8 = 8;

        // What the library's voices are told. The names of the two are ours.
        void setSndPitch() {
            for (u32 i = 0; i < mSndVoiceNum; ++i) {
                if (mpSndVoice[i]) {
                    mpSndVoice[i]->FUN_003a3014(unkB4);
                }
            }
        }
        void setSndState(u32 state) {
            for (u32 i = 0; i < mSndVoiceNum; ++i) {
                if (mpSndVoice[i]) {
                    mpSndVoice[i]->FUN_003a5e74(state);
                }
            }
        }

        // Whether it has a sound that has not been told to end. Probably: mState is set once the sound plays, and
        // mRequested is what has been asked of it.
        bool isInUse() const {
            return mState ? mRequested != 2 : mRequested == 1 || mRequested == 5;
        }
        // Whether it plays what is asked for; no resource and -1 ask for any.
        bool matches(const cResource* resource, s32 id, s32 owner) const {
            u32 count = 0;
            count += mpResource == resource || !resource;
            count += mId == id || id == -1;
            count += mOwner == owner || owner == -1;
            bool all = count == 3;
            return all;
        }

        u8 mState;
        u8 mRequested;
        cResource* mpResource; // probably the sound bank
        s32 mId;
        s32 mOwner; // probably
        char unk14[0x20];
        u32 unk34;
        MtVector3 unk38;
        MtVector3 unk48;
        char unk58[0x18];
        f32 unk70; // probably the left volume, and unk84 the right one
        char unk74[0x10];
        f32 unk84;
        char unk88[0x1c];
        u32 unkA4; // probably why it is paused
        char unkA8[0xc];
        f32 unkB4; // probably the pitch
        char unkB8[0x2c];
        u8 unkE4; // probably 0 for a sound effect and 1 for a stream
        char unkE5[0xb];
        u32 unkF0; // probably the time it started at
        u32 unkF4; // probably the time it was paused at
        u32 unkF8;
        u32 unkFC_0 : 1;
        u32 unkFC_1 : 3;
        u32 mFilterOn : 1; // the filter its voices are given, probably; the names of these and of the next four are
                           // ours
        u32 mFilterType : 3;
        f32 unk100; // probably the frequency the filter is to reach
        f32 mFilterGain;
        f32 mFilterQ;
        f32 mFilterFreq; // probably the frequency it has now
        char unk110[0x10];
        s32 mCategory : 3; // the category filter it follows, or a negative number for none
        char unk124[0x8];
        Unk003a4fec unk12C[2];
        Unk0068a1dc mVoiceFilter[2]; // one for each channel
        rLtSoundSource* mpSource;    // the samples it plays
        s32 unk1F0;                  // probably the priority of the library's voices
        SndVoice* mpSndVoice[2];     // the library's voices, one for each channel
        u32 mSndVoiceNum : 2;
        u32 unk1FC_2 : 1; // nothing is known of it
    };

    // Probably a sound effect held in memory. The names of the two kinds of voice are ours.
    struct SeVoice : public Voice {
        SeVoice();
        virtual ~SeVoice();
        virtual void vf08(); // probably starts it
        virtual void vf0C();
        virtual void vf10(); // not written
        virtual void vf14();

        void FUN_00690634(); // probably sets it to its first values
        void FUN_006908e8(); // not written; probably moves it on
        void FUN_0068f774(); // releases the resources it holds
        // Lets go of everything, for the system's destructor. The names of the two are ours.
        void shutDown() {
            mState = 0;
            FUN_0068f774();
            vf14();
            releaseResource(mpSource);
        }

        cResource* unk200;
        u16 unk204;
        u16 unk206;
        char unk208[0x4];
        f32 unk20C;
        f32 unk210;
        char unk214[0x4c];
        u32 unk260; // flags
        char unk264[0x8];
        u32 unk26C;
        f32 unk270;
        f32 unk274;
        f32 unk278;
        f32 unk27C;
        cResource* unk280;
        Unk003a1b24 unk284[2];
        char unk2B4[0xc];
        Unk003a1b24 unk2C0[2];
        char unk2F0[0x10];
    };

    // Probably a sound that is streamed from a file.
    struct StreamVoice : public Voice {
        static const u32 FLAG_UNK1 = 1; // nothing is known of it; the names of the two are ours
        static const u32 FLAG_HAS_ADPCM_STATE = 2;

        StreamVoice();
        virtual ~StreamVoice();
        virtual void vf08(); // probably starts it
        virtual void vf0C();
        virtual void vf10(); // not written
        virtual void vf14();
        virtual void vf18(); // probably goes on after a pause

        void FUN_0068402c(); // probably sets it to its first values
        void FUN_00683d38(); // not written; probably moves it on
        void FUN_0068374c(); // probably moves its fade on
        void FUN_006841b0(); // probably gets its source ready to be played
        void FUN_006845bc(); // stops it and releases what it holds

        // Stops it and waits until it has stopped. The name is ours.
        void stopAndWait() {
            vf0C();
            while (mState) {
                vf10();
                FUN_008085f4(milliSeconds(1));
            }
        }

        // Gives back what the source copied into mAdpcmState. The name is ours.
        void releaseAdpcmState() {
            if (mFlags & FLAG_HAS_ADPCM_STATE) {
                mpSource->vf60(&mAdpcmState);
                mFlags &= ~FLAG_HAS_ADPCM_STATE;
            }
        }

        // Stops it, waits until it has stopped and lets go of its source.
        void shutDown() {
            stopAndWait();
            releaseAdpcmState();
            vf14();
            releaseResource(mpSource);
        }

        u8 unk1FD;
        char unk1FE[0x2];
        f32 unk200;
        f32 unk204;
        f32 unk208;
        f32 unk20C;
        f32 unk210;
        f32 unk214;
        u32 unk218;
        u32 unk21C;
        u32 unk220;
        u32 unk224;
        u8 unk228;
        char unk229[0x3];
        u32 unk22C;
        u8 unk230;
        u8 unk231;
        u8 unk232;
        u8 unk233;
        u8 unk234;
        char unk235[0x3];
        u32 unk238;
        cResource* unk23C;
        u32 unk240;
        u32 mFlags;
        u32 unk248;
        s32 unk24C_0 : 4; // the names of these five give the first bit of each
        s32 unk24C_4 : 4;
        s32 unk24C_8 : 4;
        u32 unk24C_12 : 4;
        u32 unk24C_16 : 1;
        Unk00267658 unk250;
        Unk003a1b24 unk25C[8];
        u8* unk31C; // from the allocator
        u8* unk320; // probably the other three of its four buffers
        u8* unk324;
        u8* unk328;
        rLtSoundSource::AdpcmState mAdpcmState;
        char unk348[0x30];
    };

    // The same for a setting as a category filter and a voice's filter have it; the type and its names are ours.
    struct FilterSlot : public SettingTarget {
        Unk0068a1dc::Setting mSetting;

        void reset() {
            mIndex = 0;
            mKind = KIND_FILTER;
            mSetting.reset();
        }
    };

    // Probably a change of a category filter that is asked for. Named after its constructor.
    struct Unk0068c2f0 {
        Unk0068c2f0();
        virtual ~Unk0068c2f0();
        void FUN_0068c268(); // sets the settings to their first values

        Change mChange;
        FilterSlot unk18;
        FilterSlot unk34;
        Unk0068a1dc::Setting unk50;
        bool unk64;
        u32 unk68;
        f32 unk6C; // probably, like the two after it, a frequency, a gain and a Q
        f32 unk70;
        f32 unk74;
    };

    // The two threads, named after their vtables. The first probably runs the sounds' updates.
    class Unk0089c37c : public MtThread {
      public:
        Unk0089c37c() : MtThread(0x1000, 0, 0) {
            FUN_00806910(3);
        }
        virtual void vf18(); // not written; the thread's loop
    };

    class Unk0089c334 : public MtThread {
      public:
        Unk0089c334() : MtThread(0x4000, 0, 0) {
            FUN_00806910(4);
        }
        virtual void vf18(); // not written; the thread's loop
    };

    static const u32 CATEGORY_FILTER_COUNT = 4;
    // The category filter settings and the changes asked for. The type and its names are ours.
    struct FilterControl {
        FilterControl() : mpCategoryFilter(0) {
        }
        ~FilterControl() {
            releaseResource(mpCategoryFilter);
        }

        cResource* mpCategoryFilter;
        Unk0068c2f0 mChange[CATEGORY_FILTER_COUNT];
    };

    static const u32 SE_VOICE_COUNT = 32;
    static const u32 STREAM_VOICE_COUNT = 8;
    static const u32 LISTENER_COUNT = 4;

    // Probably a listener. Named after its constructor; the names of its members are ours.
    struct Unk006911b4 {
        MtVector3 unk00;
        MtMatrix mMatrix;  // the listening matrix
        MtMatrix mInverse; // and its inverse
    };

    // A member function that the system probably runs for an object. The names are ours.
    struct Task {
        MtObject* mpObject;
        MtProperty::Func mpFunc;
    };

    static const u32 TASK_COUNT = 8;

    sLtSound();
    virtual ~sLtSound();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf1C();
    virtual void vf28(); // the original has zero in the slot: nothing is known of its body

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

    // Probably ask the sound thread to hold still and wait until it does, and let it go on.
    void FUN_00689360();
    void FUN_0068a650();
    // The master volumes again, from a gain or, with decibels set, from decibels.
    void FUN_0068bc08(f32 value, bool decibels); // the event's
    void FUN_0068bcf4(f32 value, bool decibels); // the total
    void FUN_0068927c(f32 value, bool decibels); // the sound effects'
    void FUN_006893a4(f32 value, bool decibels); // the music's
    void FUN_0068942c(f32 value, bool decibels); // the environment's
    void FUN_0068bd7c(f32 value, bool decibels); // the voices'
    void FUN_0068c1e0(f32 value, bool decibels); // the system's
    // The state of the first streamed voice in use that plays what is asked for; 0 if none does.
    u8 FUN_00687a9c(const cResource* resource, s32 id, s32 owner);
    // Empty the two rings of requests.
    void FUN_00684928();
    void FUN_00687b90();
    // Marks how far the ring of requests is filled. The name is ours.
    void publishRequests() {
        unk92F0.FUN_0080a9f0();
        unk9330 = mpRequestWrite;
        unk92F0.FUN_0080aa64();
    }
    // Probably what the library calls when it takes one of a voice's voices back.
    static void FUN_00688320(SndVoice* sndVoice, Voice* voice);
    // Probably lets the sound thread see the requests added so far.
    void FUN_0068ae94();
    // Probably asks for a change of one of the reverbs.
    void FUN_00684884(u32 value, u32 bus, u32 time);
    void FUN_00687c80(); // probably stops every sound and lets go of the two sets
    void FUN_006883e0(); // probably what the sound thread does each time
    void FUN_00684a1c(); // not written
    void FUN_00685c64(); // probably does what was asked of each streamed voice and moves it on
    void FUN_00691934(); // probably goes on with the voices that nothing keeps paused
    void FUN_0068c16c(cResource* se, u32 id, MtObject* owner, s32 value, u32 unk);
    // Probably stop the sound effects and the streams that are asked for, as FUN_00687a9c asks: no resource and -1 ask
    // for any. The buttons "SE All Stop" and "Stream All Stop" ask for every one. Neither is written.
    void FUN_00685a90(const cResource* se, s32 id, s32 owner, bool unk);
    void FUN_00688144(const cResource* se, s32 id, s32 owner, bool unk);
    void FUN_0068d0c0(); // not written
    void FUN_0069155c(); // not written

    // Reads the values the reverb or the category filter that a setting is about has now into the setting.
    void FUN_0068e730(SettingTarget* setting);
    void FUN_0068f400(u32 no, bool enable);
    // The listening matrix of a listener, and setting it.
    MtMatrix FUN_0071d684(u32 no) const;
    bool FUN_006894bc(const MtMatrix& value, u32 no); // probably sets the listening matrix of a listener
    void FUN_0068c738(const MtMatrix& value);         // sets that of the listener mListenerNo
    // Moves to the slot of the ring after one. The name is ours.
    void advance(Request*& request);
    // Adds a request to the ring, unless it is full.
    void FUN_00683558(cResource* se, u32 id, const void* owner, const void* param, u32 unk0, u32 type, u32 command,
                      u32 unk1, u32 unk2);
    // The same for the sounds that are streamed; probably adds to a second ring. Not written.
    void FUN_00687978(cResource* se, u32 id, MtObject* owner, const void* param, u32 unk0, u32 type, u32 command,
                      u32 unk1, u32 unk2);
    // As the requests of a sound number below.
    void FUN_00683650(cResource* se, u32 id, MtObject* owner, u32 unk);
    void FUN_00684818(cResource* se, u32 id, MtObject* owner, u32 unk);
    void FUN_00685a24(cResource* se, u32 id, MtObject* owner, u32 unk);
    void FUN_00686000(cResource* se, u32 id, MtObject* owner, u32 unk0, u32 unk1);
    void FUN_0068606c(cResource* se, u32 id, MtObject* owner, uModel* model, s32 joint, u32 unk0, u32 unk1);
    void FUN_00686120(cResource* se, u32 id, MtObject* owner, const MtVector3* pos, u32 unk0, u32 unk1);
    void FUN_00689304(cResource* se, u32 id, MtObject* owner, s32 pitch, u32 unk);
    void FUN_0068bc94(cResource* se, u32 id, MtObject* owner, u32 unk, f32 volume);
    // Probably removes a task that runs on the object.
    void FUN_0068d00c(MtObject* object, void (MtObject::*task)());

    // What the sound sequence calls. The owner of a sequence's sounds is a channel.
    static void FUN_0068a710(uSoundSequence* sequence, u32 time); // moves the sequence; not written
    // FUN_0068a710 calls these two.
    void FUN_00688054(uSoundSequence::Channel* channel, s32 value);
    void FUN_00689cc8(uSoundSequence::Channel* channel, s32 value);
    void FUN_0068aedc(uSoundSequence::Channel* channel, f32 volume);
    void FUN_0068c6a0(uSoundSequence::Channel* channel, f32 brightness);
    // Probably adds a task in the first free slot; false if there is none.
    bool FUN_0068cbd0(MtObject* object, void (MtObject::*task)());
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

    bool mPauseRequest; // the names of these two are ours
    bool mPaused;
    char unk13[0x5];
    SeVoice mSeVoice[SE_VOICE_COUNT];
    StreamVoice mStreamVoice[STREAM_VOICE_COUNT];
    Request mRequest[REQUEST_COUNT];
    StreamRequest mStreamRequest[STREAM_REQUEST_COUNT];
    Unk00267658 mRequestLock;
    Unk00267658 unk92E4;
    Unk00267658 unk92F0;
    Unk00267658 unk92FC;
    u32 mSeVoiceNum;
    u32 mStreamVoiceNum;
    char unk9310[0x18];
    Request* mpRequestRead;
    Request* mpRequestWrite;
    Request* unk9330; // emptied with the two above
    StreamRequest* mpStreamRequestRead;
    StreamRequest* mpStreamRequestWrite;
    StreamRequest* unk933C;                        // emptied with the two above
    CategoryFilter mFilter[CATEGORY_FILTER_COUNT]; // the name is ours
    Reverb mReverb[REVERB_COUNT];
    f32 mTotalMasterVol; // the master volumes, as gains
    f32 mSeMasterVol;
    f32 mBgmMasterVol;
    f32 mEnvMasterVol;
    f32 mVoiceMasterVol;
    f32 mSystemMasterVol;
    f32 mEventMasterVol;
    char unk957C[0x4];
    Unk006911b4 mListener[LISTENER_COUNT];
    u32 mListenerNo;
    s8 mCorrectVolume;
    char unk97C5[0x3];
    f32 unk97C8;
    u32 unk97CC;
    u32 unk97D0; // probably what unk97CC was after the last update
    u32 unk97D4; // probably the time, as FUN_00271744 gives it
    u32 unk97D8;
    bool unk97DC; // probably, like the next, holds the pause that keeps the requests where they are
    bool unk97DD;
    char unk97DE[0x2];
    u8* unk97E0; // 0xc800 bytes of the sound library's memory
    f32 unk97E4; // probably, like the next, a pitch in cents
    f32 unk97E8;
    u32 unk97EC;
    u32 unk97F0;
    s32 unk97F4;
    Unk0089c37c mUpdateThread; // the names of the two threads and of mTaskLock are ours
    Unk00267658 unk9870;
    Unk00267658 mTaskLock;
    Unk0089c334 mThread;
    Unk00267658 unk9900;
    u8* unk990C; // 0x4000 bytes
    char unk9910[0x484];
    u32 mFlangingTimer;
    char unk9D98[0x84];
    Task mTask[TASK_COUNT]; // the name is ours
    cResource* mpCurveSet;
    cResource* mpDirectionalSet;
    ReverbControl mReverbControl;
    FilterControl mFilterControl;
    char unkA1F4[0x4];
};

#endif
