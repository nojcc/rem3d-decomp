#ifndef ENGINE_S_UNIT_H
#define ENGINE_S_UNIT_H

#include "engine/MtArray.h"
#include "engine/cSystem.h"
#include "engine/cUnit.h"

// Probably updates and draws every unit: they are linked into its move lines.
class sUnit : public cSystem {
    MT_CLASS(sUnit)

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

    class UnitGroup : public MtObject {
        MT_CLASS(UnitGroup)

        UnitGroup() : mUnit(false) {
        }
        virtual ~UnitGroup();
        virtual void vf10(MtPropertyList* list);

        const char* mName;
        MtArray mUnit;
    };

    // The list of groups of unit: the given words, or the ones the unit answers with.
    void FUN_00609808(cUnit* unit, const u32* group);
    // Takes unit out of every group.
    void FUN_00609a6c(cUnit* unit);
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

    MoveLine mMoveLine[64];
    u32 unk614;
    u32 unk618;
    UnitGroup mUnitGroup[128];
    u32 mUnitGroupNum;
    u32 unk1420[8];
};

#endif
