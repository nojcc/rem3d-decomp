#ifndef GAME_R_ARRANGE_H
#define GAME_R_ARRANGE_H

#include "engine/cResource.h"

namespace mercs {

class rArrange : public cResource {
    MT_CLASS(rArrange)

    class ArrangeList : public MtObject {
        MT_CLASS(ArrangeList)

        ArrangeList();

        char unk04[0x44];
    };

    char unk60[0x20];
};

} // namespace mercs

#endif
