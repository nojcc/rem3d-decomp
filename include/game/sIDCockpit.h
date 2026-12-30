#ifndef GAME_S_ID_COCKPIT_H
#define GAME_S_ID_COCKPIT_H

#include "engine/MtSingleton.h"

namespace mercs {

class uCharaBase;
class uItem;

// The part of the cockpit that shows what a player takes; its class is not known.
class Unk004b6534 {
  public:
    void FUN_004b6534(uItem* item, uCharaBase* owner);
    void FUN_004b66e8(uItem* item, bool arg);
};

// Only the slots used are declared.
class sIDCockpit : public MtSingleton<sIDCockpit> {
    MT_CLASS(sIDCockpit)

    virtual bool vf28(); // probably whether the cockpit has loaded
    virtual void vf2C(); // probably releases it
    virtual void vf30(); // probably builds it

    // The name is ours. The original has no code of its own for it: the linker put its one instruction in place of
    // the calls.
    Unk004b6534* getUnk24() const;

    char unk18[0xc];
    Unk004b6534* unk24;
    char unk28[0x1c];
};

} // namespace mercs

#endif
