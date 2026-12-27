#ifndef ENGINE_MT_PERFORMANCE_H
#define ENGINE_MT_PERFORMANCE_H

#include "engine/MtPerformanceCounter.h"

// Probably a clock in seconds. The class's name is registered; the names of its methods are ours.
class MtPerformance : public MtObject {
    MT_CLASS(MtPerformance)

    // The length of a tick.
    struct Unk50 {
        void init() {
            FUN_001254e4(&unk8);
            unk0 = 1.0 / unk8;
        }

        f64 unk0; // seconds in a tick
        s64 unk8; // ticks in a second
    };

    void init() {
        unk50.init();
    }
    void reset() {
        init();
        unk20.reset();
        unk08 = unk20.unk08 * unk50.unk0;
        unk10 = unk08;
        unk18 = 0.0f;
    }
    // Returns the tick count.
    s64 update() {
        unk20.update();
        s64 count = unk20.unk08;
        setTime();
        return count;
    }
    void update(s64 count) {
        unk20.update(count);
        setTime();
    }
    void setTime() {
        unk08 = unk20.getCount() * unk50.unk0;
        unk18 = (f32)unk08 - (f32)unk10;
        unk10 = unk08;
    }

    f64 unk08; // seconds at the last update
    f64 unk10; // seconds at the one before
    f32 unk18; // the time between them
    MtPerformanceCounter unk20;
    Unk50 unk50;
};

#endif
