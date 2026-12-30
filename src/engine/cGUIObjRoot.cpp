#include "engine/cGUIObjRoot.h"

#include "engine/uGUI.h"

MT_NEW_INSTANCE(cGUIObjRoot)

void cGUIObjRoot::FUN_001c98f4(u32 value) {
    if (unk74) {
        unk74->vf68(unk7C, value);
    }
}

cGUIObjRoot::~cGUIObjRoot() {
}
