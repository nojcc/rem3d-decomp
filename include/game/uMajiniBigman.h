#ifndef GAME_U_MAJINI_BIGMAN_H
#define GAME_U_MAJINI_BIGMAN_H

#include "game/uMajini.h"

namespace mercs {

class uMajiniBigman : public uMajini {
    MT_CLASS(uMajiniBigman)

    uMajiniBigman() {
        unk13F0 = false;
    }
    virtual Unk004e8b24List vf70() const;
    virtual void vf78();
    virtual u32 vfB0() const;
    virtual void vfB4(const Unk00498bf0& hit, cCharaEffect::Handle& effect);
};

} // namespace mercs

#endif
