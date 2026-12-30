#ifndef GAME_U_LASER_SIGHT_H
#define GAME_U_LASER_SIGHT_H

#include "engine/MtColor.h"
#include "game/uWeapon.h"

namespace mercs {

// The sight of a weapon, itself registered as a weapon.
class uLaserSight : public uWeapon {
    MT_CLASS(uLaserSight)

    uLaserSight();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf24();
    virtual void vf2C(cDraw* context);
    virtual void vf8C();

    // Probably a way out of the sight that is turned from its line by spread, angle round it.
    MtVector3 FUN_004f5f3c(f32 spread, f32 angle);
    void FUN_004f5198();                                    // probably moves the sight to its weapon
    MtVector3 FUN_004f5e70();                               // probably which way its ray goes
    MtVector3 FUN_004f5ea0();                               // probably where the ray starts
    bool FUN_004f5d60(const MtVector3& target, f32 radius); // probably whether its beam meets a sphere
    bool FUN_004f5e48();                                    // probably whether it is shown
    void FUN_004f5ee8(bool on);                             // probably turns it on or off
    void FUN_004f5ed0(bool on);                             // probably shows or hides it
    void FUN_004f78d4(uCharaBase* owner);                   // probably sets whose it is
    void FUN_004f78e0(uWeapon* weapon);                     // probably sets the weapon it is on

    uWeapon* unk1008;    // probably the weapon it is on
    uCharaBase* unk100C; // probably whose it is
    MtVector3 unk1010;   // probably where the ray starts
    MtVector3 unk1020;
    MtVector3 unk1030;
    MtVector3 unk1040;
    MtVector3 unk1050; // probably which way the ray goes
    f32 unk1060;
    MtVector3 unk1068;
    uCoord* unk1078; // probably whose hands it is in
    bool unk107C;    // probably whether that is a character
    bool unk107D;
    char unk107E[2];
};

} // namespace mercs

// What the sight's property list shows, shared by every sight. The names are ours.
extern bool DAT_008acfc8;       // whether the dot is drawn where the beam does not reach but meets something
extern f32 DAT_008acfd0;        // the beam's width
extern f32 DAT_008acfd4;        // the angle the beam spreads by
extern f32 DAT_008acfd8;        // how far it reaches
extern f32 DAT_008acfdc;        // the dot's size
extern f32 DAT_008acfe0;        // how far towards the camera the dot is drawn, as a part of its distance
extern f32 DAT_008acfe4;        // probably the strength the sight's attack is given
extern MtColor DAT_008acfe8;    // listed as UseFarColor
extern MtColor DAT_008db4cc[4]; // the beam's colors, at the near end
extern MtColor DAT_008db4dc[4]; // the beam's colors, at the far end
extern MtColor DAT_008db4ec[4]; // the dot's colors

#endif
