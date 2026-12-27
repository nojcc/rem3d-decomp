#ifndef DEMO_U_CHARA_BASE_H
#define DEMO_U_CHARA_BASE_H

#include "demo/uGameModel.h"

namespace app {

class Unk00459334;
class Unk0045d9b4;
class Unk003de218;

// The base of the characters.
class uCharaBase : public uGameModel {
    MT_CLASS(uCharaBase)

    virtual void vf80() {
    } // removed from every vtable in the image
    virtual void vf84() {
    } // removed from every vtable in the image
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C() {
    } // removed from every vtable in the image
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();

    bool FUN_00415bb0();

    char unkC9C[0x58];
    Unk00459334* unkCF4;
    char unkCF8[8];
    Unk0045d9b4* unkD00;
    char unkD04[0x10];
    Unk003de218* unkD14;
    char unkD18[0x18];
};

} // namespace app

#endif
