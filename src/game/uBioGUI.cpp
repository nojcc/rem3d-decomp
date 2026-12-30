#include "game/uBioGUI.h"
#include "engine/cDraw.h"
#include "engine/cGUIInstance.h"
#include "engine/cGUIVariable.h"

namespace mercs {

uBioGUI::MyDTI uBioGUI::DTI("uBioGUI", dtiOf<uGUI>(), sizeof(uBioGUI), 0, 0, 0, 1);

uBioGUI::uBioGUI(bool keepBit7) : unk16C(0), unk170(0), unk174(keepBit7) {
    mDrawView = getDrawView() | 0x10;
}

MT_NEW_INSTANCE_ARGS(uBioGUI, (false))

void uBioGUI::vf7C(Unk006f0994* step, Unk006f0994* previous) {
    if (step) {
        unk16C = step->unk0;
    }
    if (previous) {
        unk170 = previous->unk0;
    }
}

void uBioGUI::FUN_004d1f64(cGUIInstance* instance, bool visible) {
    if (visible) { // Play
        instance->mFlag |= 2;
    } else {
        instance->mFlag &= ~2;
    }
    if (visible) { // Visible
        instance->mFlag |= 1;
    } else {
        instance->mFlag &= ~1;
    }
}

void uBioGUI::FUN_004d1fdc(u32 id, s32 value) {
    if (mpResource) {
        cGUIVarInt* variable = static_cast<cGUIVarInt*>(FUN_006f0944(id));
        if (variable) {
            variable->FUN_00130bbc(value);
        }
    }
}

cGUIInstance* uBioGUI::FUN_004d2154(u32 id) {
    return FUN_006f091c(id, true);
}

void uBioGUI::vf2C(cDraw* context) {
    if (unk174 == true) {
        uGUI::vf2C(context);
    } else {
        bool bit = context->mState.unkB4_7;
        context->mState.unkB4_7 = 0;
        uGUI::vf2C(context);
        context->mState.unkB4_7 = bit;
    }
}

#ifdef NON_MATCHING
// The original calls vf20 both times; here it is inlined, so both calls go to uGUI::vf20.
void uBioGUI::FUN_004d2464(s8 arg0, u8 arg1) {
    if (!FUN_006f0b0c()) {
        vf64(true);
        uBioGUI::vf20();
    }
    FUN_004b0f04(arg0, arg1);
    uBioGUI::vf20();
}
#endif

void uBioGUI::vf20() {
    uGUI::vf20();
}

void uBioGUI::vf18() {
    uGUI::vf18();
}

cGUIInstance* uBioGUI::FUN_004d24c4(u32 id) {
    return FUN_006f091c(id, true);
}

} // namespace mercs
