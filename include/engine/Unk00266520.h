#ifndef ENGINE_UNK_00266520_H
#define ENGINE_UNK_00266520_H

#include "engine/cUnit.h"

// Probably the unit of one of sEffect's motion blur filters.
class Unk00266520 : public cUnit {
  public:
    void FUN_00266520(const u32* mask, u32 arg);

    char unk30[0x10];
    u32 unk40;
};

#endif
