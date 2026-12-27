#ifndef GAME_U_ACTION_ICON_H
#define GAME_U_ACTION_ICON_H

#include "engine/cUnit.h"
#include "engine/MtVector.h"

namespace mercs {

class uActionIcon : public cUnit {
    MT_CLASS(uActionIcon)

    class cIconParam : public MtObject {
        MT_CLASS(cIconParam)

        virtual void vf10(MtPropertyList* list);

        cIconParam();
        virtual ~cIconParam();

        u16 unk04;
        MtVector3 unk08;
        MtVector3 unk18;
        s32 unk28;
        s32 unk2C;
    };

    char unk30[0x1d8];
};

} // namespace mercs

#endif
