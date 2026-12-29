#ifndef ENGINE_C_UNIT_H
#define ENGINE_C_UNIT_H

#include "engine/MtObject.h"

struct MtSphere;
class cDraw;

// The base of the objects that are updated and drawn every frame. The names of the members that no property gives are
// ours.
class cUnit : public MtObject {
    MT_CLASS(cUnit)

    cUnit();
    virtual ~cUnit();
    virtual bool vf0C() const {
        return mBeFlag == 2 || mBeFlag == 1;
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();             // empty; out of line, so that calling it leaves the image's nop
    virtual u32 vf1C(u32 no) const { // a word of the unit's groups
        return 0;
    }
    virtual void vf20() {
    }
    virtual void vf24() {
    }
    virtual void vf28() {
    }
    virtual void vf2C(cDraw* context) {
    } // probably draws
    // Stores a sphere around the unit in *sphere and returns true, if the unit has one.
    virtual bool vf30(MtSphere* sphere) {
        return false;
    }
    virtual const char* getName();
    // The original has zero in the slot of vf38: nothing is known of its body.
    virtual void vf38();
    virtual void vf3C(); // probably ends the unit

    // How many frames the last step of time was; the accessors' names are ours.
    f32 getDeltaTime() const {
        return mDeltaTime;
    }
    bool isMove() const {
        return mBeFlag == 2 && (unk04_10 & 1);
    }
    void setMove(bool move);
    bool isDrawOn() const { // alive and moving, with Draw and bit 4 of unk04_10 set; the name is ours
        if (mBeFlag == 2 && (unk04_10 & 0x12) == 0x12) {
            return true;
        }
        return false;
    }
    // What setMove and setDraw do, for code that has it in place. The names are ours.
    void putMove(bool move) {
        if (move) {
            unk04_10 |= 1;
        } else {
            unk04_10 &= ~1;
        }
    }
    void putDraw(bool draw) {
        if (draw) {
            unk04_10 |= 2;
        } else {
            unk04_10 &= ~2;
        }
    }
    bool FUN_00493298() { // reads Draw and Trans
        return (unk04_10 & 2) != 0;
    }
    void setDraw(bool draw);
    bool isFix() const {
        return (unk04_10 & 8) != 0;
    }
    void setFix(bool fix);
    u32 getDrawMode() const {
        return mDrawMode;
    }
    void setDrawMode(u32 mode);
    u32 getDrawView() const {
        return mDrawView;
    }
    void setDrawView(u32 view);
    void setName(const char* name) {
    }
    u32 getMoveLine() const {
        return mMoveLine;
    }
    void setMoveLine(u32 line);
    u32 getBeFlag() const {
        return mBeFlag;
    }
    void setBeFlag(u32 flag);
    u32 FUN_006f105c(u32 no) const; // one of mUnitGroup

    u32 mBeFlag : 3; // 1 and 2 are alive, 2 also moves
    u32 mMoveLine : 7;
    u32 unk04_10 : 6; // bit 0: Move, bit 1: Draw, bit 3: Fix
    u32 mDrawView : 10;
    u32 unk04_26 : 6;
    u32 mDrawMode;
    cUnit* mpNext; // in its move line of sUnit
    cUnit* mpPrev;
    f32 mDeltaTime;
    u32 mUnitGroup[4];
    // The property mRno covers the whole word; the function at 0x5197b0 reads and writes its
    // bytes on their own.
    union {
        u32 mRno;
        struct {
            u32 unk28_0 : 8;
            u32 unk28_8 : 8;
            u32 unk28_16 : 8;
            u32 unk28_24 : 8;
        } unk28; // named: the compiler has no unnamed structs
    };
    u32 mUnitParam;
};

#endif
