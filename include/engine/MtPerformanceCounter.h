#ifndef ENGINE_MT_PERFORMANCE_COUNTER_H
#define ENGINE_MT_PERFORMANCE_COUNTER_H

#include "engine/MtObject.h"

// Probably store the running tick count and the ticks in a second, and return nonzero.
int FUN_001254cc(s64* count);
int FUN_001254e4(s64* frequency);

// Probably the tick count at the last two updates. The class's name is registered; the names of its methods are ours.
class MtPerformanceCounter : public MtObject {
    MT_CLASS(MtPerformanceCounter)

    s64 getCount() const {
        return unk08;
    }
    void reset() {
        FUN_001254cc(&unk08);
        unk10 = unk08;
        unk18 = 0;
        unk20 = unk28 = 0;
    }
    // Takes the difference from the count before.
    void sub() {
        unk18 = unk08 - unk10;
        unk10 = unk08;
    }
    void update(s64 count) {
        unk08 = count;
        sub();
    }
    void update() {
        FUN_001254cc(&unk08);
        unk18 = unk08 - unk10;
        unk10 = unk08;
    }

    s64 unk08; // the count now
    s64 unk10; // the count before
    s32 unk18; // the ticks between them
    s64 unk20;
    s64 unk28;
};

#endif
