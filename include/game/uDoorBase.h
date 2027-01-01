#ifndef GAME_U_DOOR_BASE_H
#define GAME_U_DOOR_BASE_H

#include "engine/MtVector.h"
#include "game/Unk005f22e0.h"
#include "game/uObjModel.h"

namespace mercs {

class uDoorBase : public uObjModel {
    MT_CLASS(uDoorBase)

    uDoorBase();
    virtual ~uDoorBase();
    virtual void vf10(MtPropertyList* list);
    virtual void vf3C();
    virtual void vf78();
    virtual void vf88();
    virtual MtVector3 vfA0() const;

    u32 mDoorFlag;
    Unk005e535c unkD84;
    MtVector3 mOpenCausePos;
    s32 mForceParam;
    char unkDAC[4];
};

} // namespace mercs

#endif
