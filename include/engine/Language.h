#ifndef ENGINE_LANGUAGE_H
#define ENGINE_LANGUAGE_H

#include "engine/MtObject.h"

// Only what is used is declared. The function is probably this class's: the linker ordered members by class name,
// and it lies between Draw's and nHID's, where those of Language would.
class Language : public MtObject {
    MT_CLASS(Language)

    static const s32 NUM = 21; // of the languages; the name is ours

    static const char* FUN_0046bed0(s32 language); // the name of a language, else null
};

#endif
