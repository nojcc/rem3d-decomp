#include "engine/rSoundSequence.h"

#include "engine/MtStream.h"
#include "engine/Unk001de250.h"

rSoundSequence::MyDTI rSoundSequence::DTI("rSoundSequence", dtiOf<cResource>(), sizeof(rSoundSequence));
rSoundSequenceIntermediate::MyDTI rSoundSequenceIntermediate::DTI("rSoundSequenceIntermediate", dtiOf<rSoundSequence>(),
                                                                  sizeof(rSoundSequenceIntermediate));

MT_NEW_INSTANCE(rSoundSequence)
MT_NEW_INSTANCE(rSoundSequenceIntermediate)

// The numbers of a standard MIDI file are stored with their high byte first. The names are ours.
static inline u16 swapBytes(u16 value) {
    u16 high = value >> 8;
    return ((value << 8) & 0xff00) + high;
}

static inline u32 swapBytes(u32 value) {
    return ((value >> 8) & 0xff00) + (value >> 24) + ((value << 8) & 0xff0000) + (value << 24);
}

// The first four bytes of the file's header and of each of its tracks.
static const u32 HEADER_CHUNK = 0x6468544d; // "MThd"
static const u32 TRACK_CHUNK = 0x6b72544d;  // "MTrk"

inline void rSoundSequence::freeTracks() {
    for (u32 i = 0; i < mTrackNum; i++) {
        DTI.FUN_008048e0()->memFree(mpTrack[i]);
    }
    DTI.FUN_008048e0()->memFree(mpTrack);
    mpTrack = 0;
    mTrackNum = 0;
}

rSoundSequence::~rSoundSequence() {
    freeTracks();
}

bool rSoundSequence::vf2C(MtStream& stream) {
    freeTracks();
    Unk001de250 reader(&stream, 0x1000);
    if (reader.vf0C() != HEADER_CHUNK || swapBytes(reader.vf0C()) != 6) {
        return false;
    }
    // The format: a file with independent tracks is not taken.
    if (swapBytes(reader.vf08()) > 1) {
        return false;
    }
    mTrackNum = swapBytes(reader.vf08());
    s16 division = swapBytes(static_cast<u16>(reader.vf14()));
    if (division < 0) {
        return false;
    }
    mDivision = division;
    mpTrack = static_cast<u8**>(DTI.FUN_008048e0()->memAlloc(mTrackNum * sizeof(u8*), 16));
    u32 i = 0;
    while (i < mTrackNum) {
        u32 id = reader.vf0C();
        u32 size = swapBytes(reader.vf0C());
        if (id != TRACK_CHUNK) {
            reader.FUN_001dddd4(size);
            continue;
        }
        mpTrack[i] = static_cast<u8*>(DTI.FUN_008048e0()->memAlloc(size, 16));
        reader.FUN_001ddd30(mpTrack[i], size);
        i++;
    }
    for (; i < mTrackNum; i++) {
        mpTrack[i] = 0;
    }
    return true;
}

u8* rSoundSequence::FUN_006c5a60(u32 track) const {
    return mpTrack && mTrackNum > track ? mpTrack[track] : 0;
}
