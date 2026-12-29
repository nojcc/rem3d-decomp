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

    void FUN_0049ad10(u32 id, bool flag); // probably plays a sound or an effect

    char unk30[0x1ad];
    u8 unk1DD;
    char unk1DE[0x22];
    s8 unk200; // the id FUN_0049ad10 was last given
    char unk201[7];
};

} // namespace mercs

#endif
