#ifndef ENGINE_U_SOUND_SEQUENCE_H
#define ENGINE_U_SOUND_SEQUENCE_H

#include "engine/Unk00267658.h"
#include "engine/cUnit.h"
#include "engine/rLtSoundBank.h"

class rSoundSequence;

u32 FUN_00271744(); // probably the time in microseconds, from the system tick

// A unit that plays a sequence of notes with up to sixteen banks of sounds. Where a property's label lacks the m, the
// member's name adds it; the names that no property gives are ours.
class uSoundSequence : public cUnit {
    MT_CLASS(uSoundSequence)

    // The values of mState. The names are ours.
    enum State {
        SEQUENCE_STOP,
        SEQUENCE_PAUSE,
        SEQUENCE_PLAY,
    };

    // One of the sixteen channels of the notes. The names of the structure and of the members without a property are
    // ours; what the controllers named in the comments set is taken from the code that handles them.
    struct Channel {
        u32 mMute : 1;
        u32 mRest : 1;
        u32 mProgram : 7;
        u32 mMidiPan : 7; // controller 10
        u32 unk00_16 : 16;
        f32 unk04; // controller 7, the volume
        f32 unk08; // controller 11, the expression
        f32 unk0C;
        f32 unk10; // controller 1, the modulation
        u32 unk14; // controller 64, the sustain pedal
        f32 unk18; // the coarse tuning, in cents
        u32 unk1C; // the fine tuning as sent
        f32 unk20; // the fine tuning
        u32 unk24; // the range of the pitch bend as sent
        f32 unk28; // the range of the pitch bend
        u32 unk2C_0 : 14;
        u32 unk2C_14 : 14;
        u32 unk2C_28 : 4;
        f32 unk30;
        u32 unk34;
        f32 unk38;
        union {
            u32 unk3C; // probably the modulation's phase, in two parts
            struct {
                u32 unk0 : 5;
                u32 unk5 : 15;
                u32 unk20 : 12;
            } unk3CBits;
        };
        f32 unk40;        // controller 91, the reverb
        f32 unk44;        // controller 74, the brightness
        u32 unk48_0 : 7;  // the registered parameter number: upper part
        u32 unk48_7 : 7;  // lower part
        u32 unk48_14 : 7; // the other parameter number: upper part
        u32 unk48_21 : 7; // lower part
        u32 mDirtyVolume : 1;
        u32 mDirtyPan : 1;
        u32 mDirtyPitch : 1;
        u32 mDirtyReverb : 1;
        u32 mDirtyBrightness : 1;
        s32 unk4C_1 : 8;
        u32 unk4C_9 : 23;
        u32 mNote[4]; // one bit for each note that is down
        f32 mVolume;
        s32 mPan;
        f32 mReverb;
        rLtSoundBank* mpBank;
    };

    // Where a track is read. The names are ours.
    struct Track {
        const u8* mpData;
        const u8* unk04;
        u32 mTime;  // of its next event, in ticks
        u8 mStatus; // the last status byte
    };

    // A point of the sequence that has a marker. The names are ours.
    struct Marker {
        const u8* mpName;
        u32 mLength;
        u32 unk08;
        u32 mTick;
        u32 mTime;
        u32 mTempo : 24;
        u32 unk14_24 : 8;
        u32 mCount : 16;
        u32 mRest : 16;
        u32 unk1C;
    };

    uSoundSequence();
    virtual ~uSoundSequence();
    virtual void vf10(MtPropertyList* list);

    void FUN_0023b4c8(u32 num);
    void FUN_0023b4cc(rSoundSequence* sequence); // sets the sequence
    void FUN_0023b570();                         // starts playing, under the caller's lock
    void FUN_0023b6e8(s8 pan, u32 channel);
    void FUN_0023b72c(); // stops, under the caller's lock
    void FUN_0023b7ac(const u8*& data, u32 status);
    void FUN_0023b9dc(u32 num);
    void FUN_0023c108(); // probably collects the markers
    void FUN_0023c5a4(); // the task of a playing sequence
    void FUN_0023c5e0(f32 volume);
    void FUN_0023c664(f32 volume, u32 channel);
    // What the bank calls to play a note. The names of the members are ours.
    struct NoteArgs {
        uSoundSequence* mpSequence;
        rLtSoundBank* mpBank;
        u32 mProgram;
        u32 mPriority;
        f32 mVolume;
        s32 mPan;
        f32 mPitch;
        u32 mNote;
        u32 mVelocity;
        Channel* mpChannel;
    };
    f32 calcReverb(const Channel* channel) const; // how much reverb a channel's notes get; the name is ours
    static bool FUN_0023c6e4(const rLtSoundBank::Region* region, void* context);
    void FUN_0023c7a8(); // goes to the start of every track
    void FUN_0023c858(const u8*& data, u32 status);
    u32 FUN_0023ce44(const u8*& data); // reads a number of one to four bytes, seven bits in each
    void FUN_0023cea0();               // resets the channels
    // Lets go of one of the sixteen banks of the sequence. Written out: releaseResource forms the member's address,
    // which is not done here. The name is ours.
    void releaseBank(u32 no) {
        if (mpBank[no]) {
            mpBank[no]->FUN_00697960();
            mpBank[no] = 0;
        }
    }
    void FUN_0023cfc0(f32 reverb, u32 channel);
    void FUN_0023d040(); // the Play button
    void FUN_0023d078(); // the Stop button
    void FUN_0023d0a8(); // the Pause button
    void FUN_0023d108(rLtSoundBank* bank, u32 no);
    void FUN_0023d164(bool mute, u32 channel);
    void FUN_0023d1ac(bool rest, u32 channel);
    void FUN_0023d1f4(u32 tempo); // in quarter notes a minute
    void FUN_0023b18c();          // not written; probably prepares the sequence
    // Empty, and the image keeps no copy of it: its call is a mov r0, r0. The name is ours.
    void unk23B4CC() {
    }

    u32 FUN_006c62d0() const;
    rSoundSequence* FUN_006c62d8() const;
    s8 FUN_006c62e0(u32 channel) const;
    u32 FUN_006c62f4() const;
    f32 FUN_006c62fc() const;
    f32 FUN_006c6340(u32 channel) const;
    f32 FUN_006c6388(const Channel* channel) const; // a channel's volume
    f32 FUN_006c6418(u32 channel) const;
    rLtSoundBank* FUN_006c64b0(u32 no) const;
    bool FUN_006c64bc(u32 channel) const;
    u32 FUN_006c64d0() const;
    bool FUN_006c64e0(u32 channel) const;

    f32 mMasterVolume;
    u32 unk34;
    u32 unk38;
    u32 mTempo; // microseconds in a quarter note
    u32 mUpdateTime;
    u8 mBasePriority;
    u8 mCategory;
    rSoundSequence* mpSequence;
    rLtSoundBank* mpBank[16];
    Track* mpTrack;
    Channel mChannel[16];
    Marker* mpMarker;
    Track* mpMarkerTrack; // the tracks as they stood at each marker
    u32 mMarkerNum;
    u32 unk79C;
    u32 mStartTime;
    u32 mPauseTime;
    u32 mLastTime;
    u32 unk7AC;
    u32 unk7B0;
    u32 mState;
    char unk7B8[0x4];
    Unk00267658 mCriticalSection; // the channels'
    Unk00267658 mStateLock;
};

#endif
