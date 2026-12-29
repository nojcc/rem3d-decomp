#ifndef ENGINE_R_SOUND_SEQUENCE_H
#define ENGINE_R_SOUND_SEQUENCE_H

#include "engine/cResource.h"

// A sequence of notes: the tracks of a standard MIDI file. The names of the members are ours.
class rSoundSequence : public cResource {
    MT_CLASS(rSoundSequence)

    virtual ~rSoundSequence();
    virtual bool vf2C(MtStream& stream);

    u8* FUN_006c5a60(u32 track) const; // a track's events, 0 past the last

    u32 mTrackNum;
    s32 mDivision; // ticks per quarter note
    u8** mpTrack;
    char unk6C[0x4];
};

#endif
