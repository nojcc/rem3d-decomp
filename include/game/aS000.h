#ifndef GAME_A_S000_H
#define GAME_A_S000_H

#include "game/aStageBase.h"

extern const char* DAT_008ab860; // the path of its archive

namespace mercs {

class aS000 : public aStageBase {
    MT_CLASS(aS000)

    virtual ~aS000();
    virtual bool vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual const char* vf40() const;
};

} // namespace mercs

#endif
