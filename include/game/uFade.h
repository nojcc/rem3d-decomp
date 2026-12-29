#ifndef GAME_U_FADE_H
#define GAME_U_FADE_H

#include "engine/MtColor.h"
#include "engine/uImagePlaneFilter.h"
#include "game/Unk005f22e0.h"

namespace mercs {

// Probably fades the screen from one colour to another. Registered under cUnit; its code is that of a
// uImagePlaneFilter.
class uFade : public uImagePlaneFilter {
    MT_CLASS(uFade)

    uFade();
    virtual ~uFade();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf20();
    virtual void vf28() {
    }
    virtual void vf2C(cDraw* draw);
    virtual void vf3C();

    void FUN_004e9f44();

    MtColor mCurColor;
    MtColor mSrcColor;
    MtColor mDstColor;
    Unk005e535c unk11C; // probably the time the fade takes
    bool mIsActive;
    bool mIsEnd;
    bool mIsWait;
};

} // namespace mercs

#endif
