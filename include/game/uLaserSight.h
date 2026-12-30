#ifndef GAME_U_LASER_SIGHT_H
#define GAME_U_LASER_SIGHT_H

#include "game/uWeapon.h"

namespace mercs {

// The sight of a weapon, itself registered as a weapon. Only the member functions used are declared.
class uLaserSight : public uWeapon {
    MT_CLASS(uLaserSight)

    uLaserSight();
    // Probably a way out of the sight that is radius off its line, angle round it.
    MtVector3 FUN_004f5f3c(f32 radius, f32 angle);
    MtVector3 FUN_004f5e70();                               // probably which way its ray goes
    MtVector3 FUN_004f5ea0();                               // probably where the ray starts
    bool FUN_004f5d60(const MtVector3& target, f32 radius); // probably casts its ray at a point
    bool FUN_004f5e48();                                    // probably whether it is shown
    void FUN_004f5ee8(bool on);                             // probably turns it on or off
    void FUN_004f5ed0(bool on);                             // probably shows or hides it
    void FUN_004f78d4(uCharaBase* owner);                   // probably sets whose it is

    char unk1008[0x78];
};

} // namespace mercs

#endif
