#ifndef DEMO_U_ACTION_ICON_H
#define DEMO_U_ACTION_ICON_H

#include "engine/cUnit.h"
#include "engine/MtVector.h"

namespace app {

class uActionIcon : public cUnit {
    MT_CLASS(uActionIcon)

    class cIconParam : public MtObject {
        MT_CLASS(cIconParam)

        virtual void vf10(MtPropertyList* list);

        cIconParam();
        virtual ~cIconParam();

        bool unk04;
        MtVector3 unk08;
        MtVector3 unk18;
        s32 unk28;
        s32 unk2C;
    };

    char unk30[0x1f8];
};

} // namespace app

#endif
