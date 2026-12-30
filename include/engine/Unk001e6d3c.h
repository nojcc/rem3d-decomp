#ifndef ENGINE_UNK_001E6D3C_H
#define ENGINE_UNK_001E6D3C_H

#include "types.h"

class MtObject;
class MtStream;

// Probably reads an object's properties from a stream. The name is after its loading function.
class Unk001e6d3c {
  public:
    explicit Unk001e6d3c(u32 size = 0x8000); // in the image only the replaced calls are left
    ~Unk001e6d3c();

    u32 FUN_001e6d3c(MtStream& stream, u32 version, MtObject* object, u32 flag); // not 0 on success
    // The same from XML, for the object named name. Not 0 on success.
    u32 FUN_001e685c(MtStream& stream, const char* name, MtObject* object, u32 unk1, u32 unk2);

    char unk00[0x100];
    u32 unk100;
    char unk104[0x238];
};

#endif
