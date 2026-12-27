#ifndef GAME_S_GAME_CONFIG_H
#define GAME_S_GAME_CONFIG_H

#include "engine/MtSingleton.h"

namespace mercs {

class sGameConfig : public MtSingleton<sGameConfig> {
    MT_CLASS(sGameConfig)

    class cControl : public MtObject {
        MT_CLASS(cControl)

        cControl();
        virtual ~cControl();
        virtual void vf10(MtPropertyList* list);

        u32 unk04;
        u8 unk08;
    };

    sGameConfig();
    virtual ~sGameConfig();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf1C();

    void setUnk28(u32 value) {
        unk28 = value;
    }
    void setUnk2C(u32 value) {
        unk2C = value;
    }

    cControl mControls[1]; // the name is ours
    u8 unk24;
    u8 unk25;
    u32 unk28;
    u32 unk2C;
};

} // namespace mercs

#endif
