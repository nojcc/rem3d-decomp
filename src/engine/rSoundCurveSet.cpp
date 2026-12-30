#include "engine/rSoundCurveSet.h"

#include "engine/MtStream.h"
#include "engine/Unk001de250.h"

rSoundCurveSet::MyDTI rSoundCurveSet::DTI("rSoundCurveSet", dtiOf<cResource>(), sizeof(rSoundCurveSet));

MT_NEW_INSTANCE(rSoundCurveSet)

// The first eight bytes of the file.
static const u32 MAGIC = 0x54534353; // "SCST"
static const u32 VERSION = 17;

rSoundCurveSet::~rSoundCurveSet() {
    operator delete(mpBuffer);
}

#ifdef NON_MATCHING
// Differs from the original in the loop over the offsets: the original unrolls it with one counter for the index and
// another for the test.
bool rSoundCurveSet::vf2C(MtStream& stream) {
    Unk001de250 reader(&stream, 0x1000);
    u32 size = reader.mpStream->vf48();
    Header* header = static_cast<Header*>(DTI.FUN_008048e0()->memAlloc(size, 16));
    if (reader.FUN_001ddd30(header, size) != size || header->mMagic != MAGIC || header->mVersion != VERSION) {
        operator delete(header);
        return false;
    }
    operator delete(mpBuffer);
    mpBuffer = reinterpret_cast<u8*>(header);
    mpCurve = reinterpret_cast<Curve*>(header + 1);
    mpOffset = reinterpret_cast<u8**>(mpCurve + header->mCurveNum);
    for (u32 i = 0; i < header->mOffsetNum; i++) {
        mpOffset[i] = mpBuffer + reinterpret_cast<u32>(mpOffset[i]);
    }
    unk6C = mpOffset + header->mOffsetNum;
    mOffsetNum = header->mOffsetNum;
    mCurveNum = header->mCurveNum;
    return true;
}
#endif
