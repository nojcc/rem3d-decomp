#ifndef ENGINE_S_VIBRATION_H
#define ENGINE_S_VIBRATION_H

#include "engine/MtSingleton.h"
#include "engine/MtVector.h"
#include "engine/ResourceHolder.h"
#include "engine/cSystem.h"

// Probably plays vibration and camera shake from vibration resources. The names of the three nested classes are ours.
class sVibration : public cSystem {
    MT_CLASS(sVibration)
    MT_SINGLETON(sVibration)

    // One vibration being played.
    class VibrateSlot {
      public:
        VibrateSlot() {
            mpVibration = 0;
            unk08 = 0;
            unk0C = 0;
            unk10 = 0;
            unk15 = 0;
            unk14 = unk15;
            mFlag = 0;
        }
        virtual ~VibrateSlot() {
            release();
        }
        void release() {
            if (mpVibration) {
                mpVibration->FUN_00697960();
                mpVibration = 0;
            }
        }
        bool isPad() const {
            return (mFlag & 1) != 0;
        }
        bool isCamera() const {
            return (mFlag & 2) != 0;
        }
        bool isActive() const {
            return mFlag != 0;
        }
        void stop() {
            release();
            mFlag = 0;
        }

        // Starts a fade of the given number of seconds, when none is under way.
        void fadeOut(f32 time) {
            if (time > 0.001f && unk20_12 == 0) {
                unk1C = (u32)(time * 1000.0f);
                unk1E = 0;
                unk20_12 = 1;
            }
        }

        cResource* mpVibration;
        u32 unk08;
        u32 unk0C;
        u32 unk10;
        u32 unk14 : 8;
        u32 unk15 : 8;
        u32 mFlag : 8; // bit 0: the pad vibrates; bit 1: the camera shakes
        u32 unk17 : 8;
        u32 unk18;
        u16 unk1C;
        u16 unk1E;
        u32 unk20_0 : 12;
        u32 unk20_12 : 4; // probably the fade's state
        u32 unk20_16 : 16;
        char unk24[0x34];
        MtVector3 unk58;
        MtVector3 unk68;
        MtVector3 unk78;
        char unk88[0x10];
    };

    // Probably a pad's output.
    class PadVibration {
      public:
        PadVibration() {
            reset();
        }
        virtual ~PadVibration() {
        }
        void reset() {
            unk04 = false;
            unk08 = unk0C = 0.0f;
        }

        bool unk04;
        f32 unk08;
        f32 unk0C;
    };

    // Probably a viewport's camera shake.
    class CameraVibration {
      public:
        CameraVibration();
        virtual ~CameraVibration() {
        }
        void reset() {
            unk04 = false;
            unk18 = DAT_008edab0;
            unk08 = unk18;
        }

        bool unk04;
        MtVector3 unk08;
        MtVector3 unk18;
    };

    // Helpers with names of ours.
    u32 countPads(u32 from) const {
        u32 num = 0;
        for (s32 i = from; i != 8; i++) {
            if (mSlot[i].isPad()) {
                num++;
            }
        }
        return num;
    }
    u32 countCameras(u32 from) const {
        u32 num = 0;
        for (s32 i = from; i != 8; i++) {
            if (mSlot[i].isCamera()) {
                num++;
            }
        }
        return num;
    }

    sVibration();
    virtual ~sVibration();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(); // stops everything
    virtual void vf1C(); // probably called once a frame
    virtual void vf20() {
    } // removed from every vtable in the image
    virtual void vf24() {
    } // removed from every vtable in the image
    virtual void vf28() const; // takes arguments, not worked out
    virtual u32 vf2C() const;  // the number of pads
    virtual u32 vf30() const;  // probably the number of viewports with a camera
    virtual u64 vf34() const;  // the time now

    void FUN_00181890();        // "Stop"
    void FUN_001818ec(u32 num); // empty: the counts can't be set
    cResource* FUN_0018191c();
    void FUN_00181924(cResource* res);
    void FUN_00182354(u32 viewport, u32 no);
    void FUN_00182970(); // "Finish": fades out what is playing
    void FUN_001829fc(); // "Request"
    u32 FUN_006bbdf0(u32 no) const;
    u32 FUN_006bbdfc() const; // the number of pad vibrations
    u32 FUN_006bbe50() const; // the number of camera shakes
    u32 FUN_006bc674() const;

    u32 mPadViewportNo[1];
    u32 mVibReqType;
    u32 mVibPad;
    u32 mVibCamera;
    u32 mVibListNo;
    u32 mVibPriority;
    MtVector3 mVibPos;
    MtObject* mpVibUnit;
    s32 mVibUnitParentNo;
    f32 mVibFinishTime;
    ResourceHolder mpVibration;
    u32 mVibrationId;
    VibrateSlot mSlot[8];
    u64 unk518;
    u32 mDeltaTime;
    f32 mDeltaTimeScale;
    PadVibration mPad[1];
    CameraVibration mCamera[8];
};

#endif
