#ifndef ENGINE_R_ARCHIVE_H
#define ENGINE_R_ARCHIVE_H

#include "engine/cResource.h"

class rArchive : public cResource {
    MT_CLASS(rArchive)

    static void FUN_0067fea8(); // probably tidies up what reads archives

    char unk60[0x18];
};

#endif
