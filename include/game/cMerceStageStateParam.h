#ifndef GAME_C_MERCE_STAGE_STATE_PARAM_H
#define GAME_C_MERCE_STAGE_STATE_PARAM_H

#include "engine/MtObject.h"
#include "types.h"

namespace mercs {

// The base of the parameters that the states of a flow share.
class cFlowStateParam : public MtObject {
    MT_CLASS(cFlowStateParam)
};

// The parameters of the states of a stage of The Mercenaries.
class cMerceStageStateParam : public cFlowStateParam {
    MT_CLASS(cMerceStageStateParam)

    u32 unk04[2];
};

} // namespace mercs

#endif
