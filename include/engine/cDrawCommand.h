#ifndef ENGINE_C_DRAW_COMMAND_H
#define ENGINE_C_DRAW_COMMAND_H

#include "types.h"

// The commands a draw context (cDraw) gathers. They are declared apart from it because sLtRender, which hands it
// their memory, is included by its header. The names are ours.

// The head of a command's block.
struct cDrawBlock {
    u32 unk0_0 : 24;
    u32 unk0_24 : 4; // the kind of command
    u32 unk0_28 : 4;
    u32 unk4;
    u32 unk8;
    char unkC[0x84];
};

// A command of the view: what it is sorted by, and its block.
struct cDrawCommand {
    u32 unk0_0 : 27;
    u32 unk0_27 : 5; // probably the layer
    cDrawBlock* unk4;
};

#endif
