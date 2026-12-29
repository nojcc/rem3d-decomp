#include "engine/uScheduler.h"
#include <string.h>

uScheduler::MyDTI uScheduler::DTI("uScheduler", dtiOf<cUnit>(), sizeof(uScheduler));
uSchedulerEdit::MyDTI uSchedulerEdit::DTI("uSchedulerEdit", dtiOf<uScheduler>(), sizeof(uSchedulerEdit), 0, 2);

MT_NEW_INSTANCE(uScheduler)
MT_NEW_INSTANCE(uSchedulerEdit)
MT_ALIGNED_NEW(uScheduler)

u32 uScheduler::FUN_0018a07c() {
    return mUnitNum;
}

void uScheduler::FUN_0018a084(u32 num) {
}

u32 uScheduler::FUN_0018a088() {
    if (!mpResource) {
        return 0;
    }
    return mpResource->vf44();
}

s32 uScheduler::FUN_0018a608(const MtDTI& type, const char* name) {
    for (u32 i = 0; i < mUnitNum; i++) {
        rScheduler::Track* data = mpUnitList[i]->mpData;
        bool found = data->mpDTI->isKindOf(type);
        if (found && !strcmp(data->mpName, name)) {
            return i;
        }
    }
    return -1;
}

void uScheduler::vf10(MtPropertyList* list) {
    cUnit::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mpScheduler", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uScheduler::FUN_0018b060),
                                  reinterpret_cast<MtProperty::SetResource>(&uScheduler::FUN_0018b2bc)));
    list->FUN_002234b8(
        MtProperty(this, "Frame", MtProperty::TYPE_U32, &uScheduler::FUN_0018b334, &uScheduler::FUN_0018b344));
    list->FUN_002234b8(
        MtProperty(this, "FrameF", MtProperty::TYPE_F32, &uScheduler::FUN_0018b384, &uScheduler::FUN_0018b40c));
    list->FUN_002234b8(MtProperty(this, "mSpeed", &mSpeed));
    list->FUN_002234b8(MtProperty(this, "mPause", &mPause));
    list->FUN_002234b8(MtProperty(this, "mLoop", &mLoop));
    list->FUN_002234b8(MtProperty(this, "mFloorFrame", &mFloorFrame, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "Marker Control", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(
        MtProperty(this, "mMarkerNo", MtProperty::TYPE_U32, &uScheduler::FUN_0018b38c, &uScheduler::FUN_0018b414));
    list->FUN_002234b8(
        MtProperty(this, "mMarkerFrame", MtProperty::TYPE_F32, &uScheduler::FUN_0018ac2c, &uScheduler::FUN_0018acf8));
    list->FUN_002234b8(MtProperty(this, "mMarkerAdjust", &mMarkerAdjust));
    list->FUN_002234b8(MtProperty(this, "UnitList", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mpUnitList", MtProperty::TYPE_CLASS_REF, &uScheduler::FUN_0018b068,
                                  &uScheduler::FUN_0018b31c, MtProperty::ATTR_10 | MtProperty::ATTR_READ_ONLY,
                                  &uScheduler::FUN_0018a07c, &uScheduler::FUN_0018a084));
}

f32 uScheduler::FUN_0018ac2c() {
    if (!mpResource) {
        return 0.0f;
    }
    rScheduler::Track* marker = mpResource->FUN_0014c1b0();
    if (!marker) {
        return mFrame;
    }
    u32 no = FUN_0018b38c();
    return mFrame - static_cast<f32>(marker->mpKey[no].mFrame);
}

// 6 words differ: the frame and the key count use each other's register in the marker search.
#ifdef NON_MATCHING
void uScheduler::FUN_0018acf8(f32 frame) {
    if (mpResource) {
        rScheduler::Track* marker = mpResource->FUN_0014c1b0();
        if (marker) {
            u32 no = FUN_0018b38c();
            f32 start = static_cast<f32>(marker->mpKey[no].mFrame);
            f32 end;
            if (no + 1 >= marker->mKeyNum) {
                end = static_cast<f32>(mpResource->vf44()) - 1.0f;
            } else {
                end = static_cast<f32>(marker->mpKey[no + 1].mFrame) - 1.0f;
            }
            mFrame = start + frame;
            mFrame = mFrame > end ? end : mFrame;
            mFrame = mFrame > start ? mFrame : start;
        }
    }
}
#endif

inline void uScheduler::endTracks() {
    if (mpTrack) {
        for (u32 i = 0; i < mTrackNum; i++) {
            if (mpTrack[i].mpData && mpTrack[i].mType == rScheduler::Track::TYPE_UNIT && mpTrack[i].mpUnit) {
                static_cast<cUnit*>(mpTrack[i].mpUnit)->vf3C();
            }
        }
        operator delete(mpTrack);
        mpTrack = 0;
    }
    operator delete(mpUnitList);
    mpUnitList = 0;
    mUnitNum = 0;
    mTrackNum = 0;
}

void uScheduler::vf3C() {
    if (!isFix() && (mBeFlag == 2 || mBeFlag == 1)) {
        mBeFlag = 3;
    }
    if (!isFix()) {
        endTracks();
    }
}

void uScheduler::vf20() {
    if (!mpResource) {
        return;
    }
    mFloorFrame = mpResource->vf48();
    if (mPrevFrame != mFrame) {
        FUN_0018a0a4(true);
        mPrevFrame = mFrame;
    } else {
        FUN_0018a0a4(false);
    }
    if (!mPause) {
        mFrame += mSpeed * getDeltaTime();
    }
    if (mSpeed < 0.0f && mFrame < 0.0f) {
        if (mLoop) {
            mFrame = static_cast<f32>(FUN_0018a088());
        } else {
            mFrame = 0.0f;
        }
    } else if (static_cast<f32>(FUN_0018a088()) <= mFrame) {
        if (mLoop) {
            mFrame = 0.0f;
        } else {
            mFrame = static_cast<f32>(FUN_0018a088());
        }
    }
}

cResource* uScheduler::FUN_0018b060() {
    return mpResource;
}

MtObject* uScheduler::FUN_0018b068(u32 no) {
    return no < mUnitNum ? mpUnitList[no]->mpUnit : 0;
}

void uScheduler::FUN_0018b084() {
    if (mpTrack) {
        for (u32 i = 0; i < mTrackNum; i++) {
            Track* track = &mpTrack[i];
            if (track->mType == rScheduler::Track::TYPE_UNIT && track->mpUnit) {
                static_cast<cUnit*>(track->mpUnit)->vf3C();
            }
        }
        operator delete(mpTrack);
        mpTrack = 0;
        mTrackNum = 0;
    }
    operator delete(mpUnitList);
    mpUnitList = 0;
    mUnitNum = 0;
    if (mpResource) {
        mTrackNum = mpResource->vf40();
        mpTrack = allocArray<Track>(DTI, mTrackNum);
        rScheduler::Track* data = mpResource->mpData->mTrack;
        for (u32 i = 0; i < mTrackNum; i++) {
            Track* track = &mpTrack[i];
            track->mpData = &data[i];
            track->mType = track->mpData->mType;
            track->mpUnit = 0;
            track->mProperty = MtProperty();
            track->unk04_8 = 0;
            if (track->mType == rScheduler::Track::TYPE_UNIT) {
                mUnitNum++;
            }
        }
        mpUnitList = allocArray<Track*>(DTI, mUnitNum);
        u32 n = 0;
        for (u32 i = 0; i < mTrackNum; i++) {
            Track* track = &mpTrack[i];
            if (track->mType == rScheduler::Track::TYPE_UNIT) {
                mpUnitList[n++] = track;
            }
        }
    }
}

void uScheduler::FUN_0018b2bc(rScheduler* resource) {
    if (mpResource != resource) {
        releaseResource(mpResource);
        mpResource = resource;
        if (mpResource) {
            mpResource->FUN_00697924();
        }
    }
    mFrame = 0.0f;
    mPrevFrame = -1.0f;
    FUN_0018b084();
}

void uScheduler::FUN_0018b31c(MtObject* unit, u32 no) {
    if (no < mUnitNum) {
        mpUnitList[no]->mpUnit = unit;
    }
}

u32 uScheduler::FUN_0018b334() {
    return static_cast<u32>(mFrame);
}

void uScheduler::FUN_0018b344(u32 frame) {
    if (mpResource) {
        mFrame = static_cast<f32>(frame);
    }
}

void uScheduler::FUN_0018b35c(bool value) {
    if (mPause != value) {
        mPause = value;
        mPrevFrame = mFrame - 1.0f;
    }
}

f32 uScheduler::FUN_0018b384() {
    return mFrame;
}

u32 uScheduler::FUN_0018b38c() {
    if (!mpResource) {
        return 0;
    }
    rScheduler::Track* marker = mpResource->FUN_0014c1b0();
    if (!marker) {
        return 0;
    }
    u32 frame = static_cast<u32>(mFrame);
    u32 i = 0;
    while (i < marker->mKeyNum) {
        if (marker->mpKey[i].mFrame > frame) {
            if (i) {
                return i - 1;
            }
            return 0;
        }
        i++;
    }
    return marker->mKeyNum - 1;
}

void uScheduler::FUN_0018b40c(f32 frame) {
    mFrame = frame;
}

void uScheduler::FUN_0018b414(u32 no) {
    if (mpResource) {
        rScheduler::Track* marker = mpResource->FUN_0014c1b0();
        if (marker) {
            if (no >= marker->mKeyNum) {
                no = marker->mKeyNum - 1;
            }
            mFrame = static_cast<f32>(marker->mpKey[no].mFrame);
        }
    }
}

uScheduler::uScheduler() {
    mpResource = 0;
    mPause = true;
    mLoop = true;
    mFrame = 0.0f;
    mSpeed = 1.0f;
    mPrevFrame = -1.0f;
    mTrackNum = 0;
    mpTrack = 0;
    mFloorFrame = false;
    mUnitNum = 0;
    mpUnitList = 0;
    mMarkerAdjust = true;
}

uScheduler::~uScheduler() {
    endTracks();
    releaseResource(mpResource);
}
