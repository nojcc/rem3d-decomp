#ifndef GAME_S_ID_COCKPIT_H
#define GAME_S_ID_COCKPIT_H

#include "engine/MtSingleton.h"

namespace mercs {

// Only the slots used are declared.
class sIDCockpit : public MtSingleton<sIDCockpit> {
    MT_CLASS(sIDCockpit)

    virtual bool vf28(); // probably whether the cockpit has loaded
    virtual void vf2C(); // probably releases it
    virtual void vf30(); // probably builds it

    char unk18[0x2c];
};

} // namespace mercs

#endif
