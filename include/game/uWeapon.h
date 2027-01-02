#ifndef GAME_U_WEAPON_H
#define GAME_U_WEAPON_H

#include "game/cCameraControlInfo.h"
#include "game/cCharaEffect.h"
#include "game/cEventCollision.h"
#include "game/classId.h"
#include "game/uItem.h"

class sCollision;

// What vf108 gives for 0 to 5: the sound requests FUN_0058b8b8 makes of mMotionSe, -1 for none. 0 to 2 are played at
// the listener; 3 to 5 stand for the same three, played at the owner's place, probably for another player's weapon.
extern const s32 DAT_00814fd4[6]; // of the handguns
extern const s32 DAT_00814fec[6]; // of the magnums
extern const s32 DAT_00815004[6]; // of the machine guns
extern const s32 DAT_0081501c[6]; // of the shotguns
extern const s32 DAT_00815034[6]; // of the rifles

namespace mercs {

class uWeapon : public uItem {
    MT_CLASS(uWeapon)

    // What a class of weapon is made with: each class has one of its own. The names are ours.
    class UnkC4 {
      public:
        f32 unk00;
        f32 unk04;
        f32 unk08;
        f32 unk0C;
        u32 unk10;
        MtVector3 unk18; // vfE0 gives it times ten, as unk48 to unk78 are given
        MtVector3 unk28;
        MtVector3 unk38;
        MtVector3 unk48;
        MtVector3 unk58;
        MtVector3 unk68;
        MtVector3 unk78;
        cCameraControlInfo unk88;
    };

    // Three vectors and what follows them, cleared as one by the constructor. The name is ours.
    class UnkEB0 {
      public:
        MtVector3 unk00;
        MtVector3 unk10;
        MtVector3 unk20;
        char unk30[0x10];
        u32 unk40; // probably the attribute word of what was met
        char unk44[4];
    };

    // What the players of a session tell each other about a weapon.
    class cNetSyncData : public cRemoteProcedure {
      public:
        // It has gone off.
        class cExplodeSyncData : public cRemoteCall {
            MT_CLASS(cExplodeSyncData)

            virtual void vf10(MtPropertyList* list);
            virtual void vf18();
            virtual void vf1C();

            cExplodeSyncData() {
                mAttribute = 0;
            }
            virtual ~cExplodeSyncData() {
            }

            MtVector3 mPos;
        };

        // It has been shot down.
        class cShootDownSyncData : public cRemoteCall {
            MT_CLASS(cShootDownSyncData)

            virtual void vf10(MtPropertyList* list);
            virtual void vf18();
            virtual void vf1C();

            cShootDownSyncData() {
                mAttribute = 0;
            }
            virtual ~cShootDownSyncData() {
            }

            MtVector3 mPos;
        };

        virtual ~cNetSyncData();
        virtual bool vf28(cRemoteCall* call, u32 arg1, u32 arg2);

        // These take the calls.
        void FUN_0058b208(cExplodeSyncData* call, u32 arg);
        void FUN_0058b3ec(cShootDownSyncData* call, u32 arg);

        // Passes a call of class D to taker; returns whether it was one. The name is ours.
        template <class D> bool takeCall(cRemoteCall* call, void (cNetSyncData::*taker)(D* call, u32 arg), u32 arg) {
            if (call->getDTI()->mID != D::DTI.mID) {
                return false;
            }
            (this->*taker)(static_cast<D*>(call), arg);
            return true;
        }

        uWeapon* mpWeapon; // the name is ours
    };

    uWeapon();
    virtual ~uWeapon();
    virtual void vf2C(cDraw* context);
    virtual void vf10(MtPropertyList* list);
    virtual void vf24();
    virtual void vf3C();
    virtual Unk004e8b24List vf70() const { // none here
        return Unk004e8b24List();
    }
    virtual bool vf74(cResource* resource, u32 no);
    virtual void vf78();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual Unk004e8b24List vfC0(const MtDTI* dti) const {
        return Unk004e8b24List();
    }
    // What the class is made with, if anything.
    virtual UnkC4* vfC4() const {
        return 0;
    }
    virtual f32 vfC8();                 // unk00
    virtual f32 vfCC();                 // unk04
    virtual f32 vfD0();                 // unk08
    virtual f32 vfD4();                 // unk0C, 1 without
    virtual u32 vfD8();                 // unk10
    virtual cCameraControlInfo* vfDC(); // unk88
    virtual MtVector3 vfE0();           // unk18; probably where it is put when thrown
    virtual MtVector3 vfE4();           // unk28; probably the angles it is put at
    virtual MtVector3 vfE8();           // unk38, ones without; probably a scale
    virtual MtVector3 vfEC();           // unk48
    virtual MtVector3 vfF0();           // unk58
    virtual MtVector3 vfF4();           // unk68
    virtual MtVector3 vfF8();           // unk78
    virtual f32 vfFC() const {          // probably a motion frame
        return 0.0f;
    }
    virtual u32 vf100() const {
        return 0;
    }
    virtual f32 vf104() const {
        return 0.0f;
    }
    virtual s32 vf108(u32 arg) const {
        return -1;
    }

    void FUN_0058cb18(f32 frame);          // starts the timer unkF50
    void FUN_0058cb60();                   // puts a weapon where vfE0 and vfE4 have it
    void FUN_0058f434();                   // what vf90 does first
    void FUN_0058f2c4();                   // probably what happens when unkF60 has run out
    void FUN_0058b8b8(u32 no);             // probably plays one of the sounds vf108 gives
    void FUN_0058bb84(u32 type, s32 arg2); // probably plays a mine's sound
    s32 FUN_0058b810();                    // probably how many it can hold
    void FUN_0058ccbc(u32 type, s32 arg2); // probably plays the sound of dynamite
    // Records how it has been set off.
    void FUN_0058f15c(uCharaBase* owner, uWeapon* weapon, const MtVector3& pos, const MtVector3& dir,
                      const MtMatrix& matrix);
    bool unkHasOwnForm(u32 motion);                                      // probably, by unk10, of a motion
    void FUN_0058c74c(u32 arg1, u32 arg2, f32 arg3, f32 arg4, f32 arg5); // probably sets a motion
    // Probably set the weapon off for its owner: thrown at a place in a direction. The arguments' types but the
    // owner's are not certain.
    void FUN_0058d2d8(uCharaBase* owner, uWeapon* weapon, const MtVector3* pos, const MtVector3* dir);
    void FUN_0058e6c4(uCharaBase* owner); // probably makes it the owner's
    void FUN_0058f55c(uCharaBase* owner, uWeapon* weapon, const MtVector3* pos, const MtVector3* dir, u32 arg);
    void FUN_0058ce08(u32 type, s32 arg2); // probably plays the sound of a launcher's shell
    void FUN_0058e7c4();                   // probably starts an effect where it breaks
    void FUN_0058cfb0();                   // probably ends its flight
    // Probably throws it for its owner from a place, a way.
    void FUN_00590b50(uCharaBase* owner, const MtVector3& pos, const MtVector3& dir, const MtMatrix& matrix);
    void FUN_0058e958(); // probably moves it while it flies
    void FUN_005937b8(const MtVector3& move, u32 arg);
    void FUN_005911e0(uCharaBase* owner, uWeapon* weapon, const MtVector3* pos, const MtVector3* dir);
    // Probably fires it for its owner, from a place in a direction.
    void FUN_0058ee88(uCharaBase* owner, const MtVector3* pos, const MtVector3* dir, u32 attackNo);
    void FUN_0058ed20(u32 type, s32 arg2); // probably plays a grenade's sound

    OwnedPtr<cRemoteProcedure> unkE2C; // probably its cNetSyncData
    u32 unkE30;                        // flags
    u32 unkE34;                        // flags
    u8 unkE38;
    u8 unkE39;
    f32 unkE3C;
    MtVector3 unkE40;
    f32 unkE50;
    u32 unkE54;
    u32 unkE58;
    u8 unkE5C;
    u8 unkE5D; // probably set for one that never runs out
    f32 unkE60;
    char unkE64[0x44];
    f32 unkEA8;
    u8 unkEAC;
    UnkEB0 unkEB0;
    MtVector3 unkEF8;
    uCharaBase* unkF08;
    u8 unkF0C; // set when a player sets up the attacks of a knife
    MtMatrix unkF10;
    Unk005e535c unkF50; // a timer
    Unk005e535c unkF60;
    Unk005e535c unkF70;
    cCharaEffect::Handle unkF80;
    cCharaEffect::Handle unkF88;
    u32 unkF90;
    OwnedPtr<cEventCollision> unkF94; // made for an rEventCollision that vf74 is given
    uCharaBase* unkF98;               // probably its owner
    u8 unkF9C;                        // probably a state
    uCharaBase* unkFA0;               // probably who shot it
    uWeapon* unkFA4;                  // probably the weapon that did
    MtVector3 unkFA8;
    MtVector3 unkFB8;
    MtMatrix unkFC8;
};

// Whether a class is made like a shot: the first of these holds the players' and the plain bullet, the second the
// enemies' arrows and rockets. The names are ours.
inline bool unkIsShot(u32 no) {
    switch (no) {
        case ID_WP_GND_LAUNCHER_EXP_SHELL:
        case ID_WP_GND_LAUNCHER_FLH_SHELL:
        case ID_WP_GND_LAUNCHER_ELE_SHELL:
        case ID_WP_RKT_LAUNCHER_SHELL:
        case ID_WP_ARCHERY_ARROW:
        case ID_WP_ARROW:
        case ID_WP_BULLET:
            return true;
    }
    return false;
}

inline bool unkIsEnemyShot(u32 no) {
    switch (no) {
        case ID_WP_ARROW:
        case ID_WP_ROCKET_EM:
        case ID_WP_ARROW2:
        case ID_WP_ROCKET_EM2:
            return true;
    }
    return false;
}

// Probably casts a ray from one place to another. What it returns is not 0 where it met something.
u32 FUN_005f0910(sCollision* collision, const MtVector3& from, const MtVector3& to, MtVector3* hitPos, u32 arg4,
                 uWeapon::UnkEB0* result, u32 arg6, u32 mask);
// Probably whether something in the stage stands on the segment.
bool FUN_005f0b48(sCollision* collision, const MtLineSegment& segment);

} // namespace mercs

#endif
