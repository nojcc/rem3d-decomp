#include "engine/rLtSoundSource.h"

rLtSoundSource::MyDTI rLtSoundSource::DTI("rLtSoundSource", dtiOf<cResource>(), sizeof(rLtSoundSource));

rLtSoundSourceADPCM::MyDTI rLtSoundSourceADPCM::DTI("rLtSoundSourceADPCM", dtiOf<rLtSoundSource>(),
                                                    sizeof(rLtSoundSourceADPCM));

MT_NEW_INSTANCE(rLtSoundSource)
MT_NEW_INSTANCE(rLtSoundSourceADPCM)

rLtSoundSource::~rLtSoundSource() {
    if (mOwnsData) {
        DTI.FUN_008048e0()->memFree(mpData);
    }
    delete mpStream;
}

void rLtSoundSource::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Channels", &mInfo.mChannels, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "SampleRate", &mInfo.mSampleRate, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "BitPerSample", &mInfo.mBitPerSample, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "BitRate", &mInfo.mBitRate, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Duration", &mInfo.mDuration, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Samples", &mInfo.mSamples, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Format", &mInfo.mFormat, MtProperty::ATTR_READ_ONLY));
}

bool rLtSoundSource::vf2C(MtStream& stream) {
    if (mOwnsData) {
        DTI.FUN_008048e0()->memFree(mpData);
        mpData = 0;
        mOwnsData = false;
    }
    delete mpStream;
    bool isFile = stream.getDTI()->isKindOf(MtFileStream::DTI);
    if (isFile) {
        mpStream = new Unk00861720;
        mpData = 0;
        mInfo.unk18 = stream.vf48();
        return vf6C();
    }
    bool isMemory = stream.getDTI()->isKindOf(MtMemoryStream::DTI);
    if (isMemory) {
        u8* data = static_cast<u8*>(static_cast<MtMemoryStream&>(stream).vf54());
        mLoadedSize = stream.vf48();
        mpData = data;
        mInfo.unk18 = mLoadedSize;
        return vf6C();
    }
    mOwnsData = true;
    u8* data = static_cast<u8*>(DTI.FUN_008048e0()->memAlloc(stream.vf48(), 16));
    if (data) {
        stream.vf34(data, stream.vf48());
        mLoadedSize = stream.vf48();
        mpData = data;
        mInfo.unk18 = mLoadedSize;
        return vf6C();
    }
    return false;
}

#ifdef NON_MATCHING
// 00231a50. Ten words off: two registers are swapped where the position is reset.
bool rLtSoundSource::vf44() {
    if (!mpData) {
        u8* data = static_cast<u8*>(DTI.FUN_008048e0()->memAlloc(mInfo.unk18, 16));
        if (!data) {
            return false;
        }
        FUN_00231eac();
        seek(0, &mPos);
        u32 size = FUN_00231fe0(data, mInfo.unk18, 0);
        FUN_002320bc();
        if (mInfo.unk18 != size) {
            DTI.FUN_008048e0()->memFree(data);
            return false;
        }
        delete mpStream;
        mpStream = 0;
        mpData = data;
        mLoadedSize = mInfo.unk18;
        mOwnsData = true;
    }
    return true;
}
#endif

void rLtSoundSource::vf48(u32* pos) {
    seek(vf58(), pos);
}

void rLtSoundSource::vf4C(u32* pos) {
    if (mInfo.unk20 != mInfo.unk24) {
        seek(vf50(), pos);
    }
}

u32 rLtSoundSource::vf50() const {
    return 0;
}

u32 rLtSoundSource::vf58() const {
    return 0;
}

bool rLtSoundSource::vf5C(void* dst, u32 size) const {
    return false;
}

void rLtSoundSource::vf60(AdpcmState* state) const {
}

bool rLtSoundSource::vf64(Request* request) {
    return false;
}

u32 rLtSoundSource::vf68() const {
    return 0;
}

bool rLtSoundSource::vf6C() {
    return false;
}

void rLtSoundSource::FUN_002321ac() {
    mCriticalSection.leave();
}

u32 rLtSoundSource::FUN_00231fe0(void* dst, u32 size, u32* pos) {
    if (!pos) {
        pos = &mPos;
    }
    if (mpData) {
        u32 position = *pos;
        if (position + size > mLoadedSize) {
            size = mLoadedSize - position;
        }
        memcpy(dst, mpData + position, size);
        u32 next = *pos + size;
        *pos = next;
        mStreamPos = next;
        return size;
    }
    if (mpStream && mpStream->vf18()) {
        if (mStreamPos != *pos) {
            mpStream->vf4C(*pos, 0);
        }
        u32 num = mpStream->vf34(dst, size);
        u32 next = *pos + num;
        *pos = next;
        mStreamPos = next;
        return num;
    }
    return 0;
}

u32 rLtSoundSource::FUN_006c55e4() const {
    u32 size = mInfo.unk18;
    return size - vf58();
}

rLtSoundSourceADPCM::~rLtSoundSourceADPCM() {
}

#ifdef NON_MATCHING
// 002f6ce0. The base function is inlined here, with the same difference.
bool rLtSoundSourceADPCM::vf44() {
    if (!rLtSoundSource::vf44()) {
        return false;
    }
    return FUN_002f6b34();
}
#endif

#ifdef NON_MATCHING
// 006cebc4. Four words off: the block number is multiplied out in another order.
u32 rLtSoundSourceADPCM::vf50() const {
    u32 offset = mInfo.unk20 / 14 * 8;
    u32 base = vf58();
    u32 block = offset / 256;
    return base + block * 256 * mInfo.mChannels;
}
#endif

u32 rLtSoundSourceADPCM::vf58() const {
    return mDataOffset;
}

bool rLtSoundSourceADPCM::vf5C(void* dst, u32 size) const {
    if (size < sizeof(AdpcmState)) {
        return false;
    }
    AdpcmState* state = static_cast<AdpcmState*>(dst);
    for (u32 i = 0; i < mInfo.mChannels; i++) {
        state->mStart[i].mPredScale = mChannel[i].mStart.mPredScale;
        state->mStart[i].mHistory1 = mChannel[i].mStart.mHistory1;
        state->mStart[i].mHistory2 = mChannel[i].mStart.mHistory2;
        bool loop = isLoop();
        if (loop) {
            state->mLoop[i].mPredScale = mChannel[i].mLoop.mPredScale;
            state->mLoop[i].mHistory1 = mChannel[i].mLoop.mHistory1;
            state->mLoop[i].mHistory2 = mChannel[i].mLoop.mHistory2;
        }
    }
    return true;
}

u32 rLtSoundSourceADPCM::vf68() const {
    return 0x2000;
}

u16* rLtSoundSourceADPCM::FUN_006cebb4(u32 channel) const {
    return const_cast<u16*>(mChannel[channel].mCoef);
}

#ifdef NON_MATCHING
// 002f6b34. Sixteen words off: the failed allocation shares the exit, and the loop is rotated.
bool rLtSoundSourceADPCM::FUN_002f6b34() {
    if (!mIsArranged && mInfo.mChannels != 1) {
        u32 size = FUN_006c55e4();
        u8* src = static_cast<u8*>(DAT_008ee120[6]->memAlloc(size, 16));
        u8* own = 0;
        u8* work = src;
        if (!src) {
            src = own = static_cast<u8*>(DTI.FUN_008048e0()->memAlloc(size, 16));
            if (!src) {
                return false;
            }
        }
        FUN_00231eac();
        vf48(0);
        FUN_00231fe0(src, size, 0);
        FUN_002320bc();
        u32 offset = vf58();
        u8* dst = mpData + offset;
        u32 pieceSize = size / mInfo.mChannels;
        u32 step = mInfo.mChannels * 256;
        for (; offset < mInfo.unk18; offset += step) {
            for (u32 i = 0; i < mInfo.mChannels; i++) {
                memcpy(dst + i * pieceSize, src, 256);
                src += 256;
            }
            dst += 256;
        }
        if (work) {
            DAT_008ee120[6]->memFree(work);
        } else if (own) {
            DTI.FUN_008048e0()->memFree(own);
        }
        mIsArranged = true;
    }
    return true;
}
#endif

#ifdef NON_MATCHING
// 002f7000. Five words off: two registers are swapped where the position is reset.
bool rLtSoundSourceADPCM::vf6C() {
    FUN_00231eac();
    seek(0, &mPos);
    Header header;
    FUN_00231fe0(&header, sizeof(header), 0);
    if (header.mMagic != 0x5044414d || header.mVersion != 3) {
        FUN_002320bc();
        return false;
    }
    mInfo.mChannels = header.mChannels;
    mInfo.mSampleRate = header.mSampleRate;
    mInfo.mBitPerSample = 4;
    mInfo.mBitRate = header.mSampleRate / 14 * header.mChannels * 64;
    mInfo.mFormat = 2;
    mInfo.unk20 = header.mLoopStart;
    mInfo.unk24 = header.mLoopEnd;
    mInfo.mSamples = header.mSamples;
    mInfo.unk28 = header.unk20;
    mInfo.mDuration = header.mDuration;
    for (u32 i = 0; i < mInfo.mChannels; i++) {
        FUN_00231fe0(FUN_006cebb4(i), sizeof(Channel), 0);
    }
    mDataOffset = mPos;
    FUN_002320bc();
    return true;
}
#endif
