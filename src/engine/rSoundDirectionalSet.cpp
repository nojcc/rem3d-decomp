#include "engine/rSoundDirectionalSet.h"

#include "engine/LtSoundFile.h"
#include "engine/MtStream.h"
#include "engine/Unk001de250.h"

#include <string.h>

rSoundDirectionalSet::MyDTI rSoundDirectionalSet::DTI("rSoundDirectionalSet", dtiOf<cResource>(),
                                                      sizeof(rSoundDirectionalSet));

MT_NEW_INSTANCE(rSoundDirectionalSet)

// The first eight bytes of the file.
static const u32 MAGIC = 0x54534453; // "SDST"
static const u32 VERSION = 7;

rSoundDirectionalSet::~rSoundDirectionalSet() {
    operator delete(mpIndex);
    operator delete(mpBuffer);
}

#ifdef NON_MATCHING
static const u32 NO_PLACE = 0xffffffff; // the place that there is none of; the name is ours

// Differs from the original in the second loop: it keeps the step and the table in other registers.
void rSoundDirectionalSet::FUN_003126b0() {
    u32 highest = 0;
    for (u32 i = 0; i < mDirectionalNum; i++) {
        if (mpDirectional[i].mId > highest) {
            highest = mpDirectional[i].mId;
        }
    }
    mIdNum = highest + 1;
    operator delete(mpIndex);
    u32 size = mIdNum * sizeof(u16);
    mpIndex = static_cast<u16*>(DTI.FUN_008048e0()->memAlloc(size, 16));
    memset(mpIndex, -1, mIdNum * sizeof(u16));
    for (u32 i = 0; i < mDirectionalNum; i++) {
        if (mpDirectional[i].mId != LT_SOUND_NO_ID) {
            mpIndex[mpDirectional[i].mId] = i;
        }
    }
}

// Makes a place in the file into an address; a macro, because armcc does not put an inline function in place here as
// the original has it. The name is ours.
#define RELOCATE(place, buffer)                   \
    if ((place) != NO_PLACE) {                    \
        (place) += reinterpret_cast<u32>(buffer); \
    } else {                                      \
        (place) = 0;                              \
    }

// Differs from the original in the order of two stores: the original puts away the number of directionals before the
// pointer to them.
bool rSoundDirectionalSet::vf2C(MtStream& stream) {
    Unk001de250 reader(&stream, 0x1000);
    u32 size = reader.mpStream->vf48();
    Header* header = static_cast<Header*>(DTI.FUN_008048e0()->memAlloc(size, 16));
    if (reader.FUN_001ddd30(header, size) != size || header->mMagic != MAGIC || header->mVersion != VERSION) {
        operator delete(header);
        return false;
    }
    operator delete(mpBuffer);
    mpBuffer = reinterpret_cast<u8*>(header);
    mDirectionalNum = header->mDirectionalNum;
    mpDirectional = reinterpret_cast<Directional*>(header + 1);
    mDataNum = header->mDataNum;
    mpData = reinterpret_cast<Data*>(mpDirectional + header->mDirectionalNum);
    for (u32 i = 0; i < mDirectionalNum; i++) {
        RELOCATE(mpDirectional[i].mPlace, mpBuffer);
    }
    for (u32 i = 0; i < mDataNum; i++) {
        RELOCATE(mpData[i].mPlace, mpBuffer);
    }
    FUN_003126b0();
    return true;
}
#endif
