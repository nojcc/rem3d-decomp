#ifndef ENGINE_U_SOUND_SE_H
#define ENGINE_U_SOUND_SE_H

#include "engine/MtVector.h"
#include "engine/cResource.h"
#include "engine/cUnit.h"
#include "engine/uModel.h"

// A unit that plays one sound, at a position or at a joint of a model.
class uSoundSe : public cUnit {
    MT_CLASS(uSoundSe)

    // The values of mSeState and mSeCallMode. The names are ours.
    enum State {
        STATE_STOP,
        STATE_PLAY,
        STATE_END_REQUEST,
    };
    enum CallMode {
        CALL_AT_POS,
        CALL_AT_MODEL,
        CALL_AT_JOINT_POS,
        CALL_AT_JOINT,
        CALL_PLAIN,
    };

    uSoundSe() {
        mpTgtModel = 0;
        mpSe = 0;
        mSeId = 0;
        mSePos = DAT_008edab0;
        mSeVolume = 100.0f;
        mSeCallMode = CALL_PLAIN;
        mSeState = STATE_STOP;
        mJointId = 0;
        mSePitch = 0.0f;
        mIsCalled = false;
        mConditionalNo = -1;
        mConditionalFlag = false;
        mEndReqMode = 0;
        mpEndRequest = 0;
        mEndRequestId = 0;
    }
    virtual ~uSoundSe();
    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    virtual void vf40() {
    } // removed from every vtable in the image
    virtual void vf44() {
    } // removed from every vtable in the image
    virtual bool vf48(); // probably whether it may play
    virtual void vf4C(cResource* se, u32 id, MtObject* owner, f32 volume);
    virtual void vf50(cResource* se, u32 id, MtObject* owner, f32 pitch);
    virtual void vf54(cResource* se, u32 id, MtObject* owner); // stops the sound
    virtual void vf58(cResource* se, u32 id, MtObject* owner);
    virtual void vf5C(cResource* se, u32 id, MtObject* owner, const MtVector3& pos);
    virtual void vf60(cResource* se, u32 id, MtObject* owner, uModel* model, s32 joint);

    void FUN_00693f6c(); // starts the sound at its model

    u32 mSeCallMode;
    uModel* mpTgtModel;
    s32 mJointId;
    cResource* mpSe;
    u32 mSeId;
    f32 mSeVolume; // percent
    MtVector3 mSePos;
    u8 mSeState;
    f32 mSePitch;
    bool mIsCalled; // whether it has been started in this state; the name is ours
    bool mConditionalFlag;
    s32 mConditionalNo;
    u8 mEndReqMode;
    cResource* mpEndRequest;
    u32 mEndRequestId;
};

#endif
