#include "engine/uSoundStream.h"

#include "engine/MtPropertyList.h"
#include "engine/sLtSound.h"

uSoundStream::MyDTI uSoundStream::DTI("uSoundStream", dtiOf<cUnit>(), sizeof(uSoundStream));

#ifdef NON_MATCHING
// Thirteen words differ: the original holds 0.0f in s1 and takes the other floats through s0, this the other way
// round.
uSoundStream::uSoundStream() {
    mpTgtModel = 0;
    mpStream = 0;
    mStreamId = 0;
    mStreamPos = DAT_008edab0;
    mStreamMode = MODE_PLAIN;
    mStreamVolume = 100.0f;
    mPrevStreamVolume = 100.0f;
    mStreamPitch = 0.0f;
    mPrevStreamPitch = 0.0f;
    mStreamJointAttach = true;
    mJointId = 0;
    unk69 = 0;
    unk6a = 1;
    mStreamCallFlag = 0;
    mPrevCallFlag = 0;
    unk68 = 1;
    unk28.unk28_0 = STATE_CALLED;
    mEndReqMode = 0;
    mpEndStream = 0;
    mEndStreamId = 0;
    mDemoStartFlag = false;
}
#endif

MT_NEW_INSTANCE(uSoundStream)

uSoundStream::~uSoundStream() {
    releaseResource(mpEndStream);
    releaseResource(mpStream);
}

void uSoundStream::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mpStream", "resource", &mpStream, 0, 0));
    list->FUN_002234b8(MtProperty(this, "mStreamId", &mStreamId));
    list->FUN_002234b8(MtProperty(this, "mStreamCallFlag", reinterpret_cast<bool*>(&mStreamCallFlag)));
    list->FUN_002234b8(MtProperty(this, "mStreamMode", &mStreamMode));
    list->FUN_002234b8(MtProperty(this, "mpTgtModel", reinterpret_cast<MtObject**>(&mpTgtModel), MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "mJointId", &mJointId));
    list->FUN_002234b8(MtProperty(this, "mStreamJointAttach", &mStreamJointAttach));
    list->FUN_002234b8(MtProperty(this, "mStreamPos", &mStreamPos));
    list->FUN_002234b8(MtProperty(this, "mStreamVolume", &mStreamVolume));
    list->FUN_002234b8(MtProperty(this, "mStreamPitch", &mStreamPitch));
    list->FUN_002234b8(MtProperty(this, "End Request", MtProperty::TYPE_PAGE_BEGIN, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mEndReqMode", &mEndReqMode));
    list->FUN_002234b8(MtProperty(this, "mpEndStream", "resource", &mpEndStream, 0, 0));
    list->FUN_002234b8(MtProperty(this, "mEndStreamId", &mEndStreamId));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
    list->FUN_002234b8(MtProperty(this, "mDemoStartFlag", &mDemoStartFlag));
    cUnit::vf10(list);
}

void uSoundStream::vf48(cResource* stream, u32 id, MtObject* owner, f32 volume) {
    if (sLtSound::mpInstance) {
        sLtSound::mpInstance->FUN_0068bc94(stream, id, owner, 0, volume * 0.01f);
    }
}

void uSoundStream::vf4C(cResource* stream, u32 id, MtObject* owner, f32 pitch) {
    if (sLtSound::mpInstance) {
        sLtSound::mpInstance->FUN_00689304(stream, id, owner, static_cast<s32>(pitch), 0);
    }
}

void uSoundStream::vf54(cResource* stream, u32 id, MtObject* owner) {
    if (sLtSound::mpInstance) {
        sLtSound::mpInstance->FUN_00686000(stream, id, owner, 0, 0);
    }
}

void uSoundStream::vf5C(cResource* stream, u32 id, MtObject* owner, uModel* model, s32 joint) {
    if (sLtSound::mpInstance) {
        sLtSound::mpInstance->FUN_0068606c(stream, id, owner, model, joint, 0, 0);
    }
}

void uSoundStream::vf58(cResource* stream, u32 id, MtObject* owner, const MtVector3& pos) {
    if (sLtSound::mpInstance) {
        sLtSound::mpInstance->FUN_00686120(stream, id, owner, &pos, 0, 0);
    }
}

void uSoundStream::vf20() {
    MtObject* owner = getOwner();
    if (mStreamCallFlag && mPrevCallFlag != mStreamCallFlag) {
        unk28.unk28_0 = STATE_CALL;
    }
    if (unk28.unk28_0 == STATE_CALL) {
        switch (mStreamMode) {
            case MODE_PLAIN:
                if (mpStream) {
                    vf54(mpStream, mStreamId, getOwner());
                }
                break;
            case MODE_AT_POS:
                if (mpStream) {
                    vf58(mpStream, mStreamId, getOwner(), mStreamPos);
                }
                break;
            case MODE_AT_JOINT:
                if (mpTgtModel && mpStream) {
                    MtVector3 pos;
                    uModel::Joint* joint = mpTgtModel->getJoint(mJointId);
                    pos.x = joint->unk08.v[3].x;
                    pos.y = joint->unk08.v[3].y;
                    pos.z = joint->unk08.v[3].z;
                    if (mStreamJointAttach) {
                        vf5C(mpStream, mStreamId, getOwner(), mpTgtModel, mJointId);
                    } else {
                        vf58(mpStream, mStreamId, getOwner(), pos);
                    }
                }
                break;
        }
        unk6a = 0;
        unk28.unk28_0 = STATE_CALLED;
    }
    mPrevCallFlag = mStreamCallFlag;
    if (mStreamVolume != mPrevStreamVolume) {
        vf48(mpStream, mStreamId, owner, mStreamVolume);
    }
    if (mStreamPitch != mPrevStreamPitch) {
        vf4C(mpStream, mStreamId, owner, mStreamPitch);
    }
    mPrevStreamVolume = mStreamVolume;
    mPrevStreamPitch = mStreamPitch;
}
