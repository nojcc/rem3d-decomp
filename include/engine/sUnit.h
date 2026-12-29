#ifndef ENGINE_S_UNIT_H
#define ENGINE_S_UNIT_H

#include "engine/MtArray.h"
#include "engine/cSystem.h"
#include "engine/cUnit.h"

class cDraw;

// Probably updates and draws every unit: they are linked into its move lines. The names of the members that no property
// gives are ours.
class sUnit : public cSystem {
    MT_CLASS(sUnit)

    // The names of the members that no property gives are ours.
    class MoveLine : public MtObject {
        MT_CLASS(MoveLine)

        MoveLine() : mpTop(0), mpBottom(0) {
            mLineNo = 63;
            mParallel = true;
            mPause = false;
            mDraw = true;
            mDeltaTime = 1.0f;
        }
        virtual ~MoveLine();
        virtual void vf10(MtPropertyList* list);

        // The properties of vf10.
        bool FUN_0060a500(); // mParallel
        void FUN_0060a508(bool parallel);
        bool FUN_0060a828();         // mDraw
        cUnit* FUN_0060a838(u32 no); // Unit
        bool FUN_0060a868();         // mPause
        void FUN_0060a878(bool draw);
        void FUN_0060a88c(cUnit* unit, u32 no);
        u32 FUN_0060a930(); // UnitNum
        void FUN_0060a958(u32 num);
        void FUN_0060a95c(bool pause);

        const char* mName;
        u32 mParallel : 1;
        u32 mPause : 1;
        u32 mDraw : 1;
        u32 mLineNo : 6;
        cUnit* mpTop;
        cUnit* mpBottom;
        f32 mDeltaTime;
    };

    // The names of the members are ours.
    class UnitGroup : public MtObject {
        MT_CLASS(UnitGroup)

        UnitGroup() : mUnit(false) {
        }
        virtual ~UnitGroup();
        virtual void vf10(MtPropertyList* list);

        const char* mName;
        MtArray mUnit;
    };

    // moveLineNum and unitGroupNum are how many of the lines and groups are used.
    sUnit(u32 moveLineNum, u32 unitGroupNum);
    virtual ~sUnit();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18(); // deletes every unit
    virtual void vf1C(); // probably called once a frame
    virtual void vf20() {
    } // removed from every vtable in the image
    virtual void vf24() {
    } // removed from every vtable in the image
    virtual void vf28();               // calls vf3C for every line
    virtual void vf2C();               // calls vf40 for every line
    virtual const char* vf30(u8 line); // the name of a line
    virtual void vf34(cDraw* context); // probably draws the units
    virtual void vf38(u8 line);        // probably moves the units of a line
    virtual void vf3C(u8 line);        // the same, with a second pass over them
    virtual void vf40(u8 line);        // like vf3C, with no last pass
    // Slots the vtable has; nothing is known of these functions.
    virtual void vf44();
    virtual void vf48();

    bool FUN_0060a2a0(u32 line, cUnit* unit, const u32* group); // links unit at the start of a move line
    bool FUN_0060a340(cUnit* unit);                             // takes unit out of its move line
    void FUN_0060a410(u32 line);                                // probably ends every unit of a line
    void FUN_0060a470();                                        // probably ends every unit

    static u32 getMoveLineNum() { // the name is ours
        return mpInstance->mMoveLineNum;
    }
    // Whether every group of unit is one of those that move. The name is ours.
    bool isMoveGroup(cUnit* unit) const {
        if (unit == 0) {
            return false;
        }
        u32 num = (mUnitGroupNum + 31) >> 5;
        for (u32 i = 0; i < num; i++) {
            if (unit->FUN_006f105c(i) & ~mMoveGroup[i]) {
                return false;
            }
        }
        return true;
    }

    // The list of groups of unit: the given words, or the ones the unit answers with.
    void FUN_00609808(cUnit* unit, const u32* group);
    // Takes unit out of every group.
    void FUN_00609a6c(cUnit* unit);
    // Probably links a unit into a move line, as addBottom does.
    void FUN_0060abd4(u32 line, cUnit* unit, const u32* group);
    void FUN_004ea2a0(cUnit* unit); // probably moves a unit that is in no move line out of line 22
    // Links unit at the end of a move line.
    bool addBottom(u32 line, cUnit* unit, const u32* group) { // the name is ours
        if (unit == 0) {
            return false;
        }
        FUN_0064eee4();
        MoveLine& moveLine = mMoveLine[line];
        if (moveLine.mpBottom) {
            moveLine.mpBottom->mpNext = unit;
        }
        unit->mpNext = 0;
        unit->mpPrev = moveLine.mpBottom;
        moveLine.mpBottom = unit;
        if (moveLine.mpTop == 0) {
            moveLine.mpTop = unit;
            unit->mpPrev = 0;
        }
        unit->mMoveLine = line;
        FUN_00609808(unit, group);
        FUN_0064ef7c();
        return true;
    }

    static sUnit* mpInstance;
    static const char* mLineName[64];  // "Line0" and on
    static const char* mGroupName[32]; // "Group0" and on

    MoveLine mMoveLine[64];
    u32 mMoveLineNum;
    u32 unk618; // a CRC of the names of the lines
    UnitGroup mUnitGroup[128];
    u32 mUnitGroupNum;
    u32 mMoveGroup[4]; // probably the groups that move
    u32 mDrawGroup[4]; // probably the groups that are drawn
};

#endif
