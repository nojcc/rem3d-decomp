#ifndef ENGINE_U_SOUND_STREAM_H
#define ENGINE_U_SOUND_STREAM_H

#include "engine/MtVector.h"
#include "engine/cResource.h"
#include "engine/cUnit.h"
#include "engine/uModel.h"

// A unit that plays one stream, at a position or at a joint of a model.
class uSoundStream : public cUnit {
    MT_CLASS(uSoundStream)

    // The values of mStreamMode, and of the low byte of mRno. The names are ours.
    enum Mode {
        MODE_AT_POS,
        MODE_AT_JOINT,
        MODE_PLAIN,
    };
    enum State {
        STATE_CALL, // the stream is to be started
        STATE_CALLED,
    };

    uSoundStream();
    virtual ~uSoundStream();
    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    // The original has zero in the slots of vf40 and vf44: nothing is known of their bodies.
    virtual void vf40();
    virtual void vf44();
    virtual void vf48(cResource* stream, u32 id, MtObject* owner, f32 volume);
    virtual void vf4C(cResource* stream, u32 id, MtObject* owner, f32 pitch);
    virtual void vf50(); // removed from the image's vtable; probably stops the stream
    virtual void vf54(cResource* stream, u32 id, MtObject* owner);
    virtual void vf58(cResource* stream, u32 id, MtObject* owner, const MtVector3& pos);
    virtual void vf5C(cResource* stream, u32 id, MtObject* owner, uModel* model, s32 joint);

    // What the sound system is given as the owner: the unit, or all bits set for none. The name is ours.
    MtObject* getOwner() {
        MtObject* owner;
        if (unk68) {
            owner = this;
        } else {
            owner = reinterpret_cast<MtObject*>(-1);
        }
        return owner;
    }

    u32 mStreamMode;
    bool mStreamJointAttach;
    uModel* mpTgtModel;
    u32 mJointId;
    cResource* mpStream;
    u32 mStreamId;
    f32 mStreamVolume; // percent
    f32 mPrevStreamVolume;
    f32 mStreamPitch;
    f32 mPrevStreamPitch;
    MtVector3 mStreamPos;
    s8 unk68;
    u8 unk69;
    u8 unk6a;
    s8 mStreamCallFlag; // the property shows it as a bool
    s8 mPrevCallFlag;
    bool mDemoStartFlag;
    u8 mEndReqMode;
    cResource* mpEndStream;
    u32 mEndStreamId;
};

#endif
