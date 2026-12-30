#ifndef GAME_U_LASER_SIGHT_H
#define GAME_U_LASER_SIGHT_H

#include "game/uWeapon.h"

namespace mercs {

// The sight of a weapon, itself registered as a weapon. Only the member function used is declared.
class uLaserSight : public uWeapon {
    MT_CLASS(uLaserSight)

    void FUN_004f5ee8(bool on); // probably turns it on or off

    char unk1008[0x78];
};

} // namespace mercs

#endif
