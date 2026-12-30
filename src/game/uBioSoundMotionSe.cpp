#include "game/uBioSoundMotionSe.h"

#include "engine/MtNullptr.h"
#include "engine/MtPropertyList.h"
#include "engine/rLtSoundRequest.h"
#include "engine/rSoundAttributeSe.h"
#include "engine/rSoundMotionSe.h"
#include "engine/sLtSound.h"
#include "game/sSoundManager.h"
#include "game/uCharaBase.h"
#include "nex/Unk0039b810.h"

namespace mercs {

uBioSoundMotionSe::MyDTI uBioSoundMotionSe::DTI("uBioSoundMotionSe", dtiOf<uSoundMotionSe>(), sizeof(uBioSoundMotionSe),
                                                0, 0, 0, 1);

// Probably stands for every request of a file. The name is ours.
static const u32 EVERY_REQUEST = 0xffffffff;

// The file of requests of the first sound that asks for the request, or 0.
inline cResource* uBioSoundMotionSe::findRequest(u32 request) const {
    cResource* se = 0;
    for (u32 i = 0; i < mpMotionSe->mData.mLength && !se; i++) {
        rSoundMotionSe::cSoundMotionSeData* data = mpMotionSe->FUN_00232700(i);
        const rSoundMotionSe::cSoundMotionSeData::Param* param;
        if (data && (param = data->getParam()) && param->mSeReqID == request) {
            se = data->mpSoundRequest;
        }
    }
    return se;
}

// What playing the sound with the number needs, or false if there is no such sound. The name is ours.
static inline bool readSound(rSoundMotionSe* motion, u32 no, cResource*& se,
                             const rSoundMotionSe::cSoundMotionSeData::Param*& param) {
    if (motion) {
        rSoundMotionSe::cSoundMotionSeData* data = motion->FUN_00232c44(no);
        if (data) {
            param = data->getParam();
            se = data->mpSoundRequest;
            if (param && se) {
                return true;
            }
        }
    }
    return false;
}

inline void uBioSoundMotionSe::play(cResource* se, u32 request) {
    sLtSound::getInstance()->FUN_006917b8(se, request, this, 0, 0);
}

inline void uBioSoundMotionSe::playAt(cResource* se, u32 request, const MtVector3& pos) {
    if (sSoundManager::getInstance()->FUN_005ab5e8(se, request, pos)) {
        sLtSound::getInstance()->FUN_006918d8(se, request, this, &pos, 0, 0);
    }
}

inline void uBioSoundMotionSe::playAtJoint(cResource* se, u32 request, uModel* model, s32 joint) {
    if (sSoundManager::getInstance()->FUN_005ab52c(se, request, model, joint)) {
        sLtSound::getInstance()->FUN_00691824(se, request, model, model, joint, 0, 0);
    }
}

void uBioSoundMotionSe::vf10(MtPropertyList* list) {
    uSoundMotionSe::vf10(list);
    list->FUN_002234b8(MtProperty(this, "AttributeSe", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uBioSoundMotionSe::FUN_005ac7f0),
                                  reinterpret_cast<MtProperty::SetResource>(&uBioSoundMotionSe::FUN_005ac8f4)));
    list->FUN_002234b8(MtProperty(this, "SoundRequest", "resource",
                                  reinterpret_cast<MtProperty::GetResource>(&uBioSoundMotionSe::FUN_005ac930),
                                  reinterpret_cast<MtProperty::SetResource>(&uBioSoundMotionSe::FUN_005ad0e0)));
    list->FUN_002234b8(MtProperty(this, "mIsFitFootstep", &mIsFitFootstep));
    list->FUN_002234b8(MtProperty(this, "mSeState", &mSeState));
}

cResource* uBioSoundMotionSe::FUN_005ac7f0() {
    return mpAttributeSe;
}

void uBioSoundMotionSe::FUN_005ac7f8(u32 no) {
    cResource* se;
    const rSoundMotionSe::cSoundMotionSeData::Param* param;
    if (readSound(mpMotionSe, no, se, param)) {
        play(se, param->mSeReqID);
    }
}

void uBioSoundMotionSe::FUN_005ac85c(u32 no, const MtVector3& pos) {
    cResource* se;
    const rSoundMotionSe::cSoundMotionSeData::Param* param;
    if (readSound(mpMotionSe, no, se, param)) {
        playAt(se, param->mSeReqID, pos);
    }
}

void uBioSoundMotionSe::FUN_005ac8f4(rSoundAttributeSe* resource) {
    setResource(mpAttributeSe, resource);
}

cResource* uBioSoundMotionSe::FUN_005ac930() {
    return mpSoundRequest;
}

void uBioSoundMotionSe::FUN_005acddc(u32 request) {
    if (mpMotionSe) {
        cResource* se = findRequest(request);
        if (se) {
            play(se, request);
        }
    } else if (mpSoundRequest) {
        play(mpSoundRequest, request);
    }
}

void uBioSoundMotionSe::FUN_005ace84(u32 request, const MtVector3& pos) {
    if (mpMotionSe) {
        cResource* se = findRequest(request);
        if (se) {
            playAt(se, request, pos);
        }
    } else if (mpSoundRequest) {
        playAt(mpSoundRequest, request, pos);
    }
}

void uBioSoundMotionSe::FUN_005acfa0(u32 request, s32 joint) {
    if (mpTarModel) {
        cResource* se = mpMotionSe ? findRequest(request) : 0;
        if (se) {
            playAtJoint(se, request, mpTarModel, joint);
        } else if (mpSoundRequest) {
            playAtJoint(mpSoundRequest, request, mpTarModel, joint);
        }
    }
}

void uBioSoundMotionSe::FUN_005ad0e0(rLtSoundRequest* resource) {
    setResource(mpSoundRequest, resource);
}

void uBioSoundMotionSe::vf3C() {
    if (!isFix() && (mBeFlag == 2 || mBeFlag == 1)) {
        mBeFlag = 3;
    }
    mpDebugSeMute = 0;
}

void uBioSoundMotionSe::vf20() {
    if (mpTarModel && mpTarModel->FUN_00719ba8()) {
        FUN_0023a854();
        FUN_005ac938();
    }
}

void uBioSoundMotionSe::vf18() {
    uSoundMotionSe::vf18();
    unk30 = 2;
    unk31 = 0;
    unk32 = 32;
    if (mpOwner) {
        for (u32 i = 0; i < mpOwner->FUN_00719ba8(); i++) {
            unk40 |= 1 << i;
        }
    } else {
        unk40 = 0;
    }
    mpDebugSeMute = mSeMute;
    mSeState = 0;
}

void uBioSoundMotionSe::FUN_005ad1fc() {
    sLtSound::getInstance()->FUN_0068f5c0(nullptr, EVERY_REQUEST, this, 0);
    if (mpTarModel) {
        sLtSound::getInstance()->FUN_0068f5c0(nullptr, EVERY_REQUEST, mpTarModel, 0);
    }
}

uBioSoundMotionSe::uBioSoundMotionSe() {
    mIsFitFootstep = true;
    mpAttributeSe = 0;
    mpSoundRequest = 0;
    mpOwner = 0;
    mSeState = 0;
    for (u32 i = 0; i < SE_MUTE_NUM; i++) {
        mSeMute[i] = false;
    }
}

MT_NEW_INSTANCE(uBioSoundMotionSe)

uBioSoundMotionSe::~uBioSoundMotionSe() {
    mpDebugSeMute = 0;
    // Probably stops request 0 of the file that sound 0 asks from, and then of the unit's own.
    if (mpMotionSe && mpAttributeSe) {
        rSoundMotionSe::cSoundMotionSeData* data = mpMotionSe->FUN_00232c44(0);
        cResource* se;
        if (data && (se = data->mpSoundRequest)) {
            sLtSound::getInstance()->FUN_0068f5c0(se, 0, this, 0);
            sLtSound::getInstance()->FUN_0068f5c0(se, 0, mpTarModel, 0);
        }
        releaseResource(mpAttributeSe);
    }
    if (mpSoundRequest) {
        sLtSound::getInstance()->FUN_0068f5c0(mpSoundRequest, 0, this, 0);
        sLtSound::getInstance()->FUN_0068f5c0(mpSoundRequest, 0, mpTarModel, 0);
        releaseResource(mpSoundRequest);
    }
}

} // namespace mercs
