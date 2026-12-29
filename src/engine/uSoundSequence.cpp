#include "engine/uSoundSequence.h"

#include "engine/MtPropertyList.h"
#include "engine/MtMath.h"
#include "engine/rLtSoundBank.h"
#include "engine/rSoundSequence.h"
#include "engine/sLtSound.h"

uSoundSequence::MyDTI uSoundSequence::DTI("uSoundSequence", dtiOf<cUnit>(), sizeof(uSoundSequence));

MT_NEW_INSTANCE(uSoundSequence)

#ifdef NON_MATCHING
// The registers are allocated in a different order.
uSoundSequence::~uSoundSequence() {
    mStateLock.FUN_0080a9f0();
    FUN_0023b72c();
    mStateLock.FUN_0080aa64();
    for (u32 i = 0; i < 16; i++) {
        releaseResource(mChannel[i].mpBank);
    }
    DTI.FUN_008048e0()->memFree(mpMarker);
    DTI.FUN_008048e0()->memFree(mpMarkerTrack);
    releaseResource(mpSequence);
    for (u32 i = 0; i < 16; i++) {
        releaseResource(mpBank[i]);
    }
}
#endif

#ifdef NON_MATCHING
// The original loads the address of the constant member pointers again for each property.
void uSoundSequence::vf10(MtPropertyList* list) {
    cUnit::vf10(list);
    list->FUN_002234b8(MtProperty(this, "Sequence", "resource",
                                  reinterpret_cast<MtProperty::Func>(&uSoundSequence::FUN_006c62d8),
                                  reinterpret_cast<MtProperty::Func>(&uSoundSequence::FUN_0023b4cc)));
    list->FUN_002234b8(MtProperty(this, "BankArray", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "Bank", "resource", reinterpret_cast<MtProperty::Func>(&uSoundSequence::FUN_006c64b0),
                   reinterpret_cast<MtProperty::Func>(&uSoundSequence::FUN_0023d108), MtProperty::ATTR_ARRAY,
                   reinterpret_cast<MtProperty::Func>(&uSoundSequence::FUN_006c62d0),
                   reinterpret_cast<MtProperty::Func>(&uSoundSequence::FUN_0023b4c8)));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "MasterVolume", MtProperty::TYPE_F32, &uSoundSequence::FUN_006c62fc,
                                  &uSoundSequence::FUN_0023c5e0));
    list->FUN_002234b8(
        MtProperty(this, "Tempo", MtProperty::TYPE_U32, &uSoundSequence::FUN_006c64d0, &uSoundSequence::FUN_0023d1f4));
    list->FUN_002234b8(MtProperty(this, "mBasePriority", &mBasePriority));
    list->FUN_002234b8(MtProperty(this, "mCategory", &mCategory));
    list->FUN_002234b8(MtProperty(this, "Remote", MtProperty::TYPE_GROUP));
    list->FUN_002234b8(MtProperty(this, "Mute", MtProperty::TYPE_BOOL, &uSoundSequence::FUN_006c64bc,
                                  &uSoundSequence::FUN_0023d164, MtProperty::ATTR_GROUP, &uSoundSequence::FUN_006c62f4,
                                  &uSoundSequence::FUN_0023b9dc));
    list->FUN_002234b8(MtProperty(this, "Rest", MtProperty::TYPE_BOOL, &uSoundSequence::FUN_006c64e0,
                                  &uSoundSequence::FUN_0023d1ac, MtProperty::ATTR_GROUP, &uSoundSequence::FUN_006c62f4,
                                  &uSoundSequence::FUN_0023b9dc));
    list->FUN_002234b8(MtProperty(this, "Volume", MtProperty::TYPE_F32, &uSoundSequence::FUN_006c6340,
                                  &uSoundSequence::FUN_0023c664, MtProperty::ATTR_GROUP, &uSoundSequence::FUN_006c62f4,
                                  &uSoundSequence::FUN_0023b9dc));
    list->FUN_002234b8(MtProperty(this, "Pan", MtProperty::TYPE_S8, &uSoundSequence::FUN_006c62e0,
                                  &uSoundSequence::FUN_0023b6e8, MtProperty::ATTR_GROUP, &uSoundSequence::FUN_006c62f4,
                                  &uSoundSequence::FUN_0023b9dc));
    list->FUN_002234b8(MtProperty(this, "Reverb", MtProperty::TYPE_F32, &uSoundSequence::FUN_006c6418,
                                  &uSoundSequence::FUN_0023cfc0, MtProperty::ATTR_GROUP, &uSoundSequence::FUN_006c62f4,
                                  &uSoundSequence::FUN_0023b9dc));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
    list->FUN_002234b8(MtProperty(this, "Play", reinterpret_cast<MtProperty::Func>(&uSoundSequence::FUN_0023d040),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "Stop", reinterpret_cast<MtProperty::Func>(&uSoundSequence::FUN_0023d078),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
    list->FUN_002234b8(MtProperty(this, "Pause", reinterpret_cast<MtProperty::Func>(&uSoundSequence::FUN_0023d0a8),
                                  MtProperty::ATTR_GROUP | MtProperty::ATTR_BUTTON));
}
#endif

void uSoundSequence::FUN_0023b4c8(u32 num) {
}

#ifdef NON_MATCHING
// The original calls the unlock and returns; here it is a tail call.
void uSoundSequence::FUN_0023b4cc(rSoundSequence* sequence) {
    mStateLock.FUN_0080a9f0();
    FUN_0023b72c();
    DTI.FUN_008048e0()->memFree(mpMarker);
    DTI.FUN_008048e0()->memFree(mpMarkerTrack);
    mpMarker = 0;
    mpMarkerTrack = 0;
    mMarkerNum = 0;
    releaseResource(mpSequence);
    mpSequence = sequence;
    if (sequence) {
        sequence->FUN_00697924();
        unk23B4CC();
        FUN_0023b18c();
    }
    mStateLock.FUN_0080aa64();
}
#endif

#ifdef NON_MATCHING
// The original calls the unlock and returns; here it is a tail call.
void uSoundSequence::FUN_0023b6e8(s8 pan, u32 channel) {
    mCriticalSection.FUN_0080a9f0();
    mChannel[channel].mPan = pan;
    mChannel[channel].mDirtyPan = 1;
    mCriticalSection.FUN_0080aa64();
}
#endif

#ifdef NON_MATCHING
// The order in which the arguments of the calls are loaded differs.
void uSoundSequence::FUN_0023b72c() {
    for (u32 i = 0; i < 16; i++) {
        sLtSound::mpInstance->FUN_00690f18(-1, &mChannel[i]);
    }
    sLtSound::mpInstance->FUN_0068d00c(this, static_cast<void (MtObject::*)()>(&uSoundSequence::FUN_0023c5a4));
    DTI.FUN_008048e0()->memFree(mpTrack);
    mpTrack = 0;
    mState = SEQUENCE_STOP;
}
#endif

void uSoundSequence::FUN_0023b9dc(u32 num) {
}

#ifdef NON_MATCHING
// The original calls the unlock and returns; here it is a tail call.
void uSoundSequence::FUN_0023c5a4() {
    mCriticalSection.FUN_0080a9f0();
    mUpdateTime = FUN_00271744();
    sLtSound::FUN_0068a710(this, FUN_00271744());
    mCriticalSection.FUN_0080aa64();
}
#endif

#ifdef NON_MATCHING
// The order of the loads and the multiplications in the loop differs.
void uSoundSequence::FUN_0023c5e0(f32 volume) {
    mMasterVolume = sLtSound::toGain(volume);
    for (u32 i = 0; i < 16; i++) {
        Channel* channel = &mChannel[i];
        sLtSound::mpInstance->FUN_0068aedc(channel, mMasterVolume * channel->unk04 * channel->unk08);
    }
}
#endif

#ifdef NON_MATCHING
// The original calls the unlock and returns; here it is a tail call.
void uSoundSequence::FUN_0023c664(f32 volume, u32 channel) {
    mCriticalSection.FUN_0080a9f0();
    mChannel[channel].mVolume = sLtSound::toGain(volume);
    mChannel[channel].mDirtyVolume = 1;
    mCriticalSection.FUN_0080aa64();
}
#endif

#ifdef NON_MATCHING
// The order of the loads and the registers differ.
bool uSoundSequence::FUN_0023c6e4(const rLtSoundBank::Region* region, void* context) {
    NoteArgs* args = static_cast<NoteArgs*>(context);
    uSoundSequence* sequence = args->mpSequence;
    rLtSoundBank* bank = args->mpBank;
    Channel* channel = args->mpChannel;
    u32 index = bank->FUN_006c0900(region);
    sLtSound::mpInstance->FUN_00691690(bank, args->mProgram, index, args->mPan, args->mPriority, channel,
                                       args->mVelocity, args->mNote, sequence->mCategory, args->mVolume, args->mPitch);
    sLtSound::mpInstance->FUN_0068cf38(
        channel, channel->mMute ? 0.0f : sequence->mMasterVolume * channel->unk40 * channel->mReverb);
    sLtSound::mpInstance->FUN_0068c6a0(channel, channel->unk44);
    return true;
}
#endif

#ifdef NON_MATCHING
// The original has a nop before the branch back.
void uSoundSequence::FUN_0023c7a8() {
    for (u32 i = 0; i < mpSequence->mTrackNum; i++) {
        Track* track = &mpTrack[i];
        track->mpData = mpSequence->FUN_006c5a60(i);
        track->mStatus = 0;
        track->mTime = FUN_0023ce44(track->mpData);
    }
}
#endif

#ifdef NON_MATCHING
// Registers and the order of parts of the switch differ.
void uSoundSequence::FUN_0023c858(const u8*& data, u32 status) {
    Channel& channel = mChannel[status & 15];
    u32 controller = *data++;
    u32 value = *data++;
    switch (controller) {
        case 6: // data entry, the upper part
            if (channel.unk48_0 != 127) {
                if (channel.unk48_0 != 0) {
                    break;
                }
                switch (channel.unk48_7) {
                    case 0:
                        channel.unk24 = (channel.unk24 & 0x7f) | (value << 7);
                        channel.unk28 = (channel.unk24 & 0x3fff) * (1.0f / 128.0f);
                        channel.mDirtyPitch = 1;
                        break;
                    case 1:
                        channel.unk1C = (channel.unk1C & 0x7f) | (value << 7);
                        channel.unk20 = static_cast<s32>((channel.unk1C & 0x3fff) - 0x2000) * 100.0f;
                        channel.mDirtyPitch = 1;
                        break;
                    case 2:
                        channel.unk18 = static_cast<s32>(value - 64) * 100.0f;
                        channel.mDirtyPitch = 1;
                        break;
                }
            } else {
                if (channel.unk48_14 == 127 || channel.unk48_14 != 0) {
                    break;
                }
                switch (channel.unk48_21) {
                    case 0:
                        channel.unk2C_0 = (channel.unk2C_0 & 0x7f) | (value << 7);
                        break;
                    case 1:
                        channel.unk2C_14 = (channel.unk2C_14 & 0x7f) | (value << 7);
                        channel.unk30 = channel.unk2C_14 * 100.0f * (1.0f / 128.0f);
                        break;
                    case 2:
                        channel.unk34 = (channel.unk34 & 0x7f) | (value << 7);
                        channel.unk38 = (channel.unk34 & 0x3fff) * (1.0f / 16384.0f);
                        break;
                    case 3:
                        channel.unk4C_1 = value - 64;
                        break;
                }
            }
            break;
        case 38: // data entry, the lower part
            if (channel.unk48_0 != 127) {
                if (channel.unk48_0 != 0) {
                    break;
                }
                switch (channel.unk48_7) {
                    case 0:
                        channel.unk24 = (channel.unk24 & 0x3f80) | value;
                        channel.unk28 = (channel.unk24 & 0x3fff) * (1.0f / 128.0f);
                        channel.mDirtyPitch = 1;
                        break;
                    case 1:
                        channel.unk1C = (channel.unk1C & 0x3f80) | value;
                        channel.unk20 = static_cast<s32>((channel.unk1C & 0x3fff) - 0x2000) * 100.0f;
                        channel.mDirtyPitch = 1;
                        break;
                }
            } else {
                if (channel.unk48_14 == 127 || channel.unk48_14 != 0) {
                    break;
                }
                switch (channel.unk48_21) {
                    case 0:
                        channel.unk2C_0 = (channel.unk2C_0 & 0x3f80) | value;
                        break;
                    case 1:
                        channel.unk2C_14 = (channel.unk2C_14 & 0x3f80) | value;
                        channel.unk30 = channel.unk2C_14 * 100.0f * (1.0f / 128.0f);
                        break;
                    case 2:
                        channel.unk34 = (channel.unk34 & 0x3f80) | value;
                        channel.unk38 = (channel.unk34 & 0x3fff) * (1.0f / 16384.0f);
                        break;
                }
            }
            break;
        case 98:
            channel.unk48_21 = value;
            break;
        case 100:
            channel.unk48_7 = value;
            break;
        case 101:
            channel.unk48_0 = value;
            if (value == 127) {
                channel.unk48_7 = 127;
                channel.unk48_14 = 127;
                channel.unk48_21 = 127;
            }
            break;
        case 1:
            if (channel.unk10 == 0.0f) {
                channel.unk3C = 0;
            }
            channel.unk10 = value * (1.0f / 127.0f);
            break;
        case 11:
            channel.unk08 = value * (1.0f / 127.0f);
            if (mState == SEQUENCE_PLAY) {
                channel.mDirtyVolume = 1;
            }
            break;
        case 7:
            channel.unk04 = value * (1.0f / 127.0f);
            if (mState == SEQUENCE_PLAY) {
                channel.mDirtyVolume = 1;
            }
            break;
        case 10:
            channel.mMidiPan = value;
            if (mState == SEQUENCE_PLAY) {
                channel.mDirtyPan = 1;
            }
            break;
        case 64: // the sustain pedal
            if (value == 0) {
                if (mState == SEQUENCE_PLAY) {
                    for (u32 i = 0; i < 92; i++) {
                        if (!(channel.mNote[i >> 5] & (1 << (i & 31)))) {
                            sLtSound::mpInstance->FUN_00690f18(i, &channel);
                        }
                    }
                }
                channel.unk14 = 0;
            } else {
                channel.unk14 = 1;
            }
            break;
        case 74:
            channel.unk44 = static_cast<s32>(value - 64) * 2.0f * (1.0f / 63.0f);
            if (mState == SEQUENCE_PLAY) {
                channel.mDirtyBrightness = 1;
            }
            break;
        case 91:
            channel.unk40 = value * (1.0f / 127.0f);
            if (mState == SEQUENCE_PLAY) {
                channel.mDirtyReverb = 1;
            }
            break;
        case 99:
            channel.unk48_14 = value;
            break;
        case 0: // the bank
            releaseResource(channel.mpBank);
            if (value < 16) {
                channel.mpBank = mpBank[value];
                if (channel.mpBank) {
                    channel.mpBank->FUN_00697924();
                }
            }
            break;
    }
}
#endif

u32 uSoundSequence::FUN_0023ce44(const u8*& data) {
    const u8* p = data;
    u32 value = *p & 0x7f;
    if (*p & 0x80) {
        for (u32 i = 0; i < 3; i++) {
            value <<= 7;
            value += *++p & 0x7f;
            if (!(*p & 0x80)) {
                break;
            }
        }
    }
    ++p;
    data = p;
    return value;
}

void uSoundSequence::FUN_0023cea0() {
    for (u32 i = 0; i < 16; i++) {
        Channel* channel = &mChannel[i];
        if (channel->mpBank) {
            channel->mpBank->FUN_00697960();
            channel->mpBank = 0;
        }
        channel->mpBank = mpBank[0];
        if (channel->mpBank) {
            channel->mpBank->FUN_00697924();
        }
        channel->mProgram = 0;
        channel->mMidiPan = 64;
        channel->unk04 = 1.0f;
        channel->unk08 = 1.0f;
        channel->unk10 = 0.0f;
        channel->unk14 = 0;
        channel->unk0C = 0.0f;
        channel->unk18 = 0.0f;
        channel->unk1C = 0x2000;
        channel->unk20 = 0.0f;
        channel->unk24 = 0x100;
        channel->unk28 = 2.0f;
        channel->unk2C_0 = 0x400;
        channel->unk2C_14 = 1;
        channel->unk30 = 100.0f / 128.0f;
        channel->unk34 = 0;
        channel->unk38 = 0.0f;
        channel->unk3C = 0;
        channel->unk40 = 0.0f;
        channel->unk44 = 0.0f;
        channel->unk48_0 = 127;
        channel->unk48_7 = 127;
        channel->unk48_14 = 127;
        channel->unk48_21 = 127;
        channel->mDirtyVolume = 0;
        channel->mDirtyPan = 0;
        channel->mDirtyPitch = 0;
        channel->mDirtyReverb = 0;
        channel->mDirtyBrightness = 0;
        channel->unk4C_1 = 0;
        channel->mNote[0] = 0;
        channel->mNote[1] = 0;
        channel->mNote[2] = 0;
        channel->mNote[3] = 0;
    }
}

#ifdef NON_MATCHING
// The original calls the unlock and returns; here it is a tail call.
void uSoundSequence::FUN_0023cfc0(f32 reverb, u32 channel) {
    mCriticalSection.FUN_0080a9f0();
    mChannel[channel].mReverb = sLtSound::toGain(reverb);
    mChannel[channel].mDirtyReverb = 1;
    mCriticalSection.FUN_0080aa64();
}
#endif

#ifdef NON_MATCHING
// The original calls the unlock and returns; here it is a tail call.
void uSoundSequence::FUN_0023d040() {
    if (mState != SEQUENCE_PLAY) {
        mStateLock.FUN_0080a9f0();
        FUN_0023b570();
        mStateLock.FUN_0080aa64();
    }
}
#endif

#ifdef NON_MATCHING
// The original calls the unlock and returns; here it is a tail call.
void uSoundSequence::FUN_0023d078() {
    mStateLock.FUN_0080a9f0();
    FUN_0023b72c();
    mStateLock.FUN_0080aa64();
}
#endif

#ifdef NON_MATCHING
// The original calls the unlock and returns; here it is a tail call.
void uSoundSequence::FUN_0023d0a8() {
    mStateLock.FUN_0080a9f0();
    sLtSound::mpInstance->FUN_0068d00c(this, static_cast<void (MtObject::*)()>(&uSoundSequence::FUN_0023c5a4));
    if (mState == SEQUENCE_PLAY) {
        mPauseTime = FUN_00271744();
        mState = SEQUENCE_PAUSE;
    }
    mStateLock.FUN_0080aa64();
}
#endif

#ifdef NON_MATCHING
// The original calls the unlock and returns; here it is a tail call.
void uSoundSequence::FUN_0023d108(rLtSoundBank* bank, u32 no) {
    mStateLock.FUN_0080a9f0();
    FUN_0023b72c();
    releaseResource(mpBank[no]);
    mpBank[no] = bank;
    if (bank) {
        bank->FUN_00697924();
    }
    mStateLock.FUN_0080aa64();
}
#endif

#ifdef NON_MATCHING
// The original calls the unlock and returns; here it is a tail call.
void uSoundSequence::FUN_0023d164(bool mute, u32 channel) {
    mCriticalSection.FUN_0080a9f0();
    mChannel[channel].mMute = mute;
    mCriticalSection.FUN_0080aa64();
}
#endif

#ifdef NON_MATCHING
// The original calls the unlock and returns; here it is a tail call.
void uSoundSequence::FUN_0023d1ac(bool rest, u32 channel) {
    mCriticalSection.FUN_0080a9f0();
    mChannel[channel].mRest = rest;
    mCriticalSection.FUN_0080aa64();
}
#endif

#ifdef NON_MATCHING
// The original calls the unlock and returns; here it is a tail call.
void uSoundSequence::FUN_0023d1f4(u32 tempo) {
    mCriticalSection.FUN_0080a9f0();
    u32 old = mTempo;
    mTempo = 60000000 / tempo;
    u32 now = FUN_00271744();
    mStartTime = now - static_cast<u32>(static_cast<u64>(now - mStartTime) * mTempo / old);
    mCriticalSection.FUN_0080aa64();
}
#endif

#ifdef NON_MATCHING
void uSoundSequence::unk23B4CC() {
}
#endif

u32 uSoundSequence::FUN_006c62d0() const {
    return 16;
}

rSoundSequence* uSoundSequence::FUN_006c62d8() const {
    return mpSequence;
}

s8 uSoundSequence::FUN_006c62e0(u32 channel) const {
    return mChannel[channel].mPan;
}

u32 uSoundSequence::FUN_006c62f4() const {
    return 16;
}

f32 uSoundSequence::FUN_006c62fc() const {
    return mMasterVolume >= 0.001f ? sLtSound::toDecibels(mMasterVolume) : -60.0f;
}

f32 uSoundSequence::FUN_006c6340(u32 channel) const {
    return sLtSound::toDecibels(mChannel[channel].mVolume);
}

#ifdef NON_MATCHING
// Three of the float registers differ.
f32 uSoundSequence::FUN_006c6388(const Channel* channel) const {
    f32 volume = mMasterVolume * channel->unk04 * (channel->unk08 * channel->mVolume);
    if (channel->unk10 != 0.0f && (channel->unk34 & 0x3fff)) {
        u32 phase = channel->unk3CBits.unk5 | (channel->unk3CBits.unk20 << 15);
        volume = MtMax(0.0f, volume * (1.0f + channel->unk38 * channel->unk10 * DAT_008e5990[phase & 0xfff]));
    }
    return volume;
}
#endif

f32 uSoundSequence::FUN_006c6418(u32 channel) const {
    return sLtSound::toDecibels(mChannel[channel].mReverb);
}

rLtSoundBank* uSoundSequence::FUN_006c64b0(u32 no) const {
    return mpBank[no];
}

bool uSoundSequence::FUN_006c64bc(u32 channel) const {
    return mChannel[channel].mMute;
}

u32 uSoundSequence::FUN_006c64d0() const {
    return 60000000 / mTempo;
}

bool uSoundSequence::FUN_006c64e0(u32 channel) const {
    return mChannel[channel].mRest;
}
