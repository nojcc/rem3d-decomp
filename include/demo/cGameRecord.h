#ifndef DEMO_C_GAME_RECORD_H
#define DEMO_C_GAME_RECORD_H

#include "engine/MtObject.h"

namespace app {

// 4 bytes. It has no members and declares no properties.
class cGameRecord : public MtObject {
    MT_CLASS(cGameRecord)

    virtual void vf10(MtPropertyList* list);
    virtual void vf18(); // arguments not known
    virtual void vf1C(); // arguments not known
};

} // namespace app

#endif
