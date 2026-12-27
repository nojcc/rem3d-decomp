#ifndef GAME_U_ACTION_ICON_H
#define GAME_U_ACTION_ICON_H

#include "engine/cUnit.h"
#include "engine/MtVector.h"

namespace mercs {

class uActionIcon : public cUnit {
    MT_CLASS(uActionIcon)

    class cIconParam : public MtObject {
        MT_CLASS(cIconParam)

        cIconParam();
        virtual ~cIconParam();
        virtual void vf10(MtPropertyList* list);

        u16 mType; // registered as a signed 32-bit value
        MtVector3 mIconPos;
        MtVector3 mIconNormal;
        MtObject* mpParent;
        s32 mParentNo;
    };

    char unk30[0x1d8];
};

} // namespace mercs

#endif
