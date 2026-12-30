#include "engine/cGUIObjTextureSet.h"

MT_NEW_INSTANCE(cGUIObjTextureSet)

void cGUIObjTextureSet::vf40(const ExtendData* data) {
    rGUI* gui = unk78;
    if (gui) {
        unkE0 = data->num;
        unkE8 = data->unk04;
        mpEntry = unkE0 ? data->entries : 0;
        unkEC = gui->unk7C;
    }
}
