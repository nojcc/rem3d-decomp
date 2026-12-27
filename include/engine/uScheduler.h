#ifndef ENGINE_U_SCHEDULER_H
#define ENGINE_U_SCHEDULER_H

#include "engine/cUnit.h"
#include "engine/rScheduler.h"

// Probably plays what a rScheduler holds.
class uScheduler : public cUnit {
    MT_CLASS(uScheduler)

    uScheduler();

    void FUN_0018b2bc(rScheduler* resource); // probably sets the resource it plays
    void FUN_0018b35c(s8 value);

    u32 unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C; // probably its speed
    s8 unk40;
    u8 unk41;
    u8 unk42[2];
    u32 unk44;
    u32 unk48;
    u32 unk4C;
    rScheduler* mpResource; // the name is ours
};

#endif
