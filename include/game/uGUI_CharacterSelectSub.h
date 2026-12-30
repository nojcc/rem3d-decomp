#ifndef GAME_U_GUI_CHARACTER_SELECT_SUB_H
#define GAME_U_GUI_CHARACTER_SELECT_SUB_H

#include "engine/cGUIInstAnimControl.h"
#include "engine/sNetwork.h"
#include "game/uBioGUI.h"

namespace mercs {

class sDuoManager;
class uSaveDataManager;

// The lower screen of the character select: the characters and their costumes, the skills and the sets of weapons.
class uGUI_CharacterSelectSub : public uBioGUI {
    MT_CLASS(uGUI_CharacterSelectSub)

    typedef void (uGUI_CharacterSelectSub::*Func)();

    uGUI_CharacterSelectSub();
    virtual ~uGUI_CharacterSelectSub();
    virtual void vf10(MtPropertyList* list);
    virtual void vf20();
    virtual void vf2C(cDraw* context);
    virtual void vf7C(Unk006f0994* step, Unk006f0994* previous);

    void FUN_004ccb4c(); // leaves the screen
    void FUN_004ccc60(); // probably answers what the other player does
    void FUN_004ccee8(); // picks a skill
    void FUN_004cd824(); // probably buys a set of weapons
    void FUN_004cdb00(); // picks a set of weapons
    void FUN_004ce060(); // probably shows a message before leaving
    void FUN_004ce0f4(); // brings the main menu back before leaving
    void FUN_004ce1dc(); // picks a character
    void FUN_004ce8fc(); // finds the skills that are new
    void FUN_004ce988(); // finds the sets of weapons that can be taken
    void FUN_004ceb10(); // shows the sets of weapons
    s32 FUN_004cedd8(s32 no);
    s32 FUN_004cef74(s32 id);
    s32 FUN_004cf268(s32 no);
    s32 FUN_004cf404(s32 no);
    s32 FUN_004cf480(s32 no);
    void FUN_004cf61c(); // shows which characters are open
    void FUN_004cfa74(); // shows the chosen character
    void FUN_004cfccc(bool show);
    s32 FUN_004cfe64(s32 no);
    void FUN_004cfed4(); // shows the skills
    void FUN_004d0160(u32 no, s32 value);
    void FUN_004d0260(); // shows the chosen character in the main menu
    void FUN_004d0388(); // loads the layout

    // Changes the costume. The name is ours.
    void toggleCostume();
    // Turns unk18D on or off, if the character can be taken. The name is ours.
    void toggleUnk18D();
    // Goes from the skills back to the slots. The name is ours.
    void backToSlots();
    // The number the save data keeps the character and costume under. The name is ours.
    s32 getSaveNo() const;
    // Lets the unit that saves go. The name is ours.
    void releaseSaveData();
    // Probably whether the error means that the other player is gone. The name is ours.
    static bool isLost(const MtNetObject::Fatal& error);

    // Sets the message to show before leaving if the error is one to report, or else closes the cut-in. The name is
    // ours.
    void setLeaveMessage(sDuoManager* duo, MtNetObject::Fatal* error, s32 message);

    // Goes on to a step's function unless the screen is being left. The name is ours.
    void setFunc(Func func) {
        if (mFunc != &uGUI_CharacterSelectSub::FUN_004ccb4c && mFunc != &uGUI_CharacterSelectSub::FUN_004ce0f4) {
            mFunc = func;
        }
    }

    Func mFunc; // what the screen does in the step it is in
    u8 unk180;  // probably which of the screen's lists is shown
    uSaveDataManager* unk184;
    s32 unk188;  // the character, or -1
    s8 unk18C;   // the costume
    bool unk18D; // probably set while the character is being decided
    s32 unk190;  // the slot a skill is picked for
    s32 unk194;  // the skill under the cursor, or -1
    bool unk198;
    bool unk199;
    u8 unk19A[30]; // by skill, whether it is new
    s32 unk1B8;    // the set of weapons
    u32 unk1BC;    // the step of FUN_004cd824
    u8 unk1C0[9];  // by set of weapons, whether it can be taken
    u8 unk1C9;
    u8 unk1CA;
    s32 unk1CC; // the step of FUN_004ce0f4
    s32 unk1D0; // the message to show before leaving
    u8 unk1D4;
    u8 unk1D5[2][8];             // by costume and character, whether it is new
    cGUIInstance* unk1E8[8];     // the marks on new characters
    cGUIInstance* unk208[9];     // on new sets of weapons
    cGUIInstance* unk22C[30];    // on new skills
    cGUIInstAnimControl* unk2A4; // an animation that is waited for
};

} // namespace mercs

#endif
