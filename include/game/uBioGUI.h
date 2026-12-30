#ifndef GAME_U_BIO_GUI_H
#define GAME_U_BIO_GUI_H

#include "engine/uGUI.h"

namespace mercs {

// The base of the game's GUI units.
class uBioGUI : public uGUI {
    MT_CLASS(uBioGUI)

    // keepBit7: draws without clearing the draw context's bit that the other GUIs of the game clear.
    uBioGUI(bool keepBit7);
    virtual void vf18();
    virtual void vf20();
    virtual void vf2C(cDraw* context);
    virtual void vf7C(Unk006f0994* step, Unk006f0994* previous);
    // The virtual function this class adds. The original has zero in its slot: nothing is known of its body.
    virtual bool vfB0();

    void FUN_004b0f04(s8 arg0, u8 arg1);
    void FUN_004d1a20(u32 id); // probably goes to the step with the number
    // Shows an instance and starts it playing, or hides and stops it.
    void FUN_004d1f64(cGUIInstance* instance, bool visible);
    void FUN_004d1fdc(u32 id, s32 value); // sets the integer variable with the id, if the layout has it
    s32 FUN_004d2044(bool arg);           // probably the id of the instance at the touched point
    cGUIInstance* FUN_004d2154(u32 id);   // the instance with the id
    void FUN_004d2464(s8 arg0, u8 arg1);
    cGUIInstance* FUN_004d24c4(u32 id); // the instance with the id

    u32 unk16C;  // the number of the step last gone to
    u32 unk170;  // the number of the step before it
    bool unk174; // the constructor's argument
    u8 unk175;   // uGUI_CutIn keeps in it what it was last asked
    s8 unk176;   // the arguments FUN_004b0f04 was last given
    u8 unk177;
};

} // namespace mercs

#endif
