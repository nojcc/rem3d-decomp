#ifndef GAME_A_STAGE_BASE_H
#define GAME_A_STAGE_BASE_H

#include "engine/cArea.h"

namespace mercs {

class cFlowManageArea : public cArea {
    MT_CLASS(cFlowManageArea)

    char unk1C[0x30];
};

class aStageBase : public cFlowManageArea {
    MT_CLASS(aStageBase)

    char unk4C[0x158];
};

} // namespace mercs

#endif
