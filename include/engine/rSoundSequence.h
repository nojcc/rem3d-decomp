#ifndef ENGINE_R_SOUND_SEQUENCE_H
#define ENGINE_R_SOUND_SEQUENCE_H

#include "engine/cResource.h"

// A sequence of notes: the tracks of a standard MIDI file. The names of the members are ours.
class rSoundSequence : public cResource {
    MT_CLASS(rSoundSequence)

    rSoundSequence() {
        mAttr = 18;
        mDivision = 0;
        mTrackNum = 0;
        mpTrack = 0;
    }
    virtual ~rSoundSequence();
    virtual const char* vf1C() const {
        return "mid";
    }
    virtual bool vf2C(MtStream& stream);
    // vf30 to vf3C are removed from the image's vtable.
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();

    void freeTracks();                 // frees what was loaded; the name is ours
    u8* FUN_006c5a60(u32 track) const; // a track's events, 0 past the last

    u32 mTrackNum;
    s32 mDivision; // ticks per quarter note
    u8** mpTrack;
};

// The same under another attribute. Probably a sequence as the tools keep it.
class rSoundSequenceIntermediate : public rSoundSequence {
    MT_CLASS(rSoundSequenceIntermediate)

    rSoundSequenceIntermediate() {
        mAttr = 8;
    }
};

#endif
