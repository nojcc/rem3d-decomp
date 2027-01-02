#ifndef GAME_U_MERCE_POPOKARIMU_H
#define GAME_U_MERCE_POPOKARIMU_H

#include "game/uMerceEnemy.h"

namespace mercs {

// What FUN_00514410 is given about what a test hit; only what it reads is declared. The name is ours.
struct Unk00514410 {
    u32 unk00[2];
    const u32* unk08; // probably the attributes of the triangle
};

class uMercePopokarimu : public uMerceEnemy {
    MT_CLASS(uMercePopokarimu)

    virtual ~uMercePopokarimu();
    virtual void vf10(MtPropertyList* list);
    virtual void vf2C(cDraw* context);
    virtual void vf3C();
    virtual Unk004e8b24List vf70() const;
    virtual void vf78();
    virtual u32 vfB0() const;
    virtual void vfB4(const Unk00498bf0& hit, cCharaEffect::Handle& effect);
    virtual void vfC0(s32 state);
    virtual bool vfD0(const Unk00498bf0& hit);
    virtual f32 vfD8(const Unk00498bf0& hit, f32 value);
    virtual s8 vf10C();
    virtual bool vf110();

    void FUN_005131a0();
    bool FUN_005130a0();                     // probably whether something is above it
    bool FUN_00514100(const MtVector3& pos); // probably whether the way there is clear
    bool FUN_00514320();
    bool FUN_00514410(const Unk00514410* info); // probably whether a test takes a triangle
    bool FUN_00514428(MtVector3& pos);          // raises pos while it looks for the nearest place
    void FUN_00513190();                        // sets unk1394 to 7
    void FUN_005142d4();                        // counts unk1390 down
    void FUN_005133b4(u32 no);                  // probably moves it to place no of seven

    s8 unk1384;
    bool unk1385; // probably set when it is to be seen to do action 13
    f32 unk1388;  // probably how long it still waits
    f32 unk138C;
    f32 unk1390; // probably the time it cannot grab again
    u32 unk1394; // probably the place it warps to
    bool unk1398;
    char unk1399[0xf];
    MtVector3 unk13A8; // the scale it has outside a warp
};

// Values tuned in the data. uMercePopokarimuThink.h and cMercePopokarimuState.h describe the others.
extern f32 DAT_008ac684; // probably how fast it goes, and in other states
extern f32 DAT_008ac688;
extern f32 DAT_008ac68c;
extern f32 DAT_008ac6a4; // probably how near its partner is
extern u32 DAT_008ac6ac;
extern f32 DAT_008ac6b0;
extern f32 DAT_008ac6b8; // probably the start and length of the line that looks above it
extern f32 DAT_008ac6bc;
extern f32 DAT_008ac6c4; // probably the same for another look
extern f32 DAT_008ac6c8;
extern f32 DAT_008ac6f4; // probably how far a place it warps to may be

extern const MtVector3 DAT_008daa98[]; // probably the seven places it warps to
extern const MtVector3 DAT_008dab08[]; // probably two places
extern const f32 DAT_008148ac[];       // probably the squared distance from each of them

} // namespace mercs

#endif
