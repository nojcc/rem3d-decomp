#include "engine/uSoundSe.h"

#include "engine/MtPropertyList.h"
#include "engine/sLtSound.h"
#include "engine/uModel.h"

uSoundSe::MyDTI uSoundSe::DTI("uSoundSe", dtiOf<cUnit>(), sizeof(uSoundSe));

MT_NEW_INSTANCE(uSoundSe)

uSoundSe::~uSoundSe() {
    releaseResource(mpEndRequest);
    releaseResource(mpSe);
}

void uSoundSe::vf10(MtPropertyList* list) {
    list->FUN_002234b8(MtProperty(this, "mSeState", &mSeState));
    list->FUN_002234b8(MtProperty(this, "mSeCallMode", &mSeCallMode));
    list->FUN_002234b8(MtProperty(this, "mpTgtModel", reinterpret_cast<MtObject**>(&mpTgtModel), MtProperty::ATTR_10));
    list->FUN_002234b8(MtProperty(this, "mJointId", &mJointId));
    list->FUN_002234b8(MtProperty(this, "mpSe", "resource", &mpSe, 0, 0));
    list->FUN_002234b8(MtProperty(this, "mSeId", &mSeId));
    list->FUN_002234b8(MtProperty(this, "mSeVolume", &mSeVolume));
    list->FUN_002234b8(MtProperty(this, "mSePitch", &mSePitch));
    list->FUN_002234b8(MtProperty(this, "mSePos", &mSePos));
    list->FUN_002234b8(MtProperty(this, "mConditionalFlag", &mConditionalFlag));
    list->FUN_002234b8(MtProperty(this, "mConditionalNo", &mConditionalNo));
    list->FUN_002234b8(MtProperty(this, "End Request", MtProperty::TYPE_PAGE_BEGIN, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mEndReqMode", &mEndReqMode));
    list->FUN_002234b8(MtProperty(this, "mpEndRequest", "resource", &mpEndRequest, 0, 0));
    list->FUN_002234b8(MtProperty(this, "mEndRequestId", &mEndRequestId));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_PAGE_END));
}

bool uSoundSe::vf48() {
    return true;
}

void uSoundSe::vf20() {
    if (!vf48()) {
        return;
    }
    vf4C(mpSe, mSeId, this, mSeVolume);
    vf50(mpSe, mSeId, this, mSePitch);
    switch (mSeState) {
        case STATE_STOP:
            mIsCalled = false;
            break;
        case STATE_PLAY:
            if (!mIsCalled) {
                switch (mSeCallMode) {
                    case CALL_PLAIN:
                        if (mpSe) {
                            vf58(mpSe, mSeId, this);
                        }
                        break;
                    case CALL_AT_POS:
                        if (mpSe) {
                            vf5C(mpSe, mSeId, this, mSePos);
                        }
                        break;
                    case CALL_AT_MODEL:
                    case CALL_AT_JOINT_POS:
                    case CALL_AT_JOINT:
                        FUN_00693f6c();
                        break;
                }
                mIsCalled = true;
            }
            break;
        case STATE_END_REQUEST:
            vf54(mpSe, mSeId, this);
            mSeState = STATE_STOP;
            mIsCalled = false;
            break;
    }
}

void uSoundSe::vf4C(cResource* se, u32 id, MtObject* owner, f32 volume) {
    if (sLtSound::mpInstance) {
        sLtSound::mpInstance->FUN_006880a8(se, id, owner, 0, volume * 0.01f);
    }
}

void uSoundSe::vf50(cResource* se, u32 id, MtObject* owner, f32 pitch) {
    if (sLtSound::mpInstance) {
        sLtSound::mpInstance->FUN_0068617c(se, id, owner, static_cast<s32>(pitch), 0);
    }
}

void uSoundSe::vf54(cResource* se, u32 id, MtObject* owner) {
    if (sLtSound::mpInstance) {
        sLtSound::mpInstance->FUN_0068f5c0(se, id, owner, 0);
    }
}

void uSoundSe::FUN_00693f6c() {
    if (!mpTgtModel || !mpSe) {
        return;
    }
    switch (mSeCallMode) {
        case CALL_AT_MODEL:
            vf60(mpSe, mSeId, this, mpTgtModel, -1);
            break;
        case CALL_AT_JOINT_POS: {
            MtVector3 pos;
            uModel::Joint* joint = mpTgtModel->getJoint(mJointId);
            if (joint) {
                pos.x = joint->unk08.v[3].x;
                pos.y = joint->unk08.v[3].y;
                pos.z = joint->unk08.v[3].z;
                vf5C(mpSe, mSeId, this, pos);
            }
            break;
        }
        case CALL_AT_JOINT:
            vf60(mpSe, mSeId, this, mpTgtModel, mJointId);
            break;
    }
}

void uSoundSe::vf58(cResource* se, u32 id, MtObject* owner) {
    if (sLtSound::mpInstance) {
        sLtSound::mpInstance->FUN_006917b8(se, id, owner, 0, 0);
    }
}

void uSoundSe::vf60(cResource* se, u32 id, MtObject* owner, uModel* model, s32 joint) {
    if (sLtSound::mpInstance) {
        sLtSound::mpInstance->FUN_00691824(se, id, owner, model, joint, 0, 0);
    }
}

void uSoundSe::vf5C(cResource* se, u32 id, MtObject* owner, const MtVector3& pos) {
    if (sLtSound::mpInstance) {
        sLtSound::mpInstance->FUN_006918d8(se, id, owner, &pos, 0, 0);
    }
}
