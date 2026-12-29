#ifndef ENGINE_S_APP_H
#define ENGINE_S_APP_H

#include "engine/MtPropertyList.h"
#include "engine/MtSingleton.h"
#include "engine/cSystem.h"

// The system of the program. Only what written code uses is declared, without the virtual functions; the names of
// the members and of Choice are ours. It holds a list of the settings that can be changed while the program runs.
class sApp : public cSystem {
    MT_CLASS(sApp)
    MT_PLAIN_SINGLETON(sApp)

    // One setting of the list. Its members are not declared.
    class Item : public MtObject {
        MT_CLASS(Item)

        char unk04[0x58];
    };

    // One choice of a setting.
    struct Choice {
        const char* mName;
        u32 mValue;
    };

    // Probably adds a setting with its least and greatest values.
    bool FUN_00470ae8(u32 arg0, const MtProperty& prop, u32 least, u32 most, MtProperty::Func func, u32 arg5);
    // Probably adds a setting with a list of choices.
    bool FUN_00470b34(u32 arg0, const MtProperty& prop, const Choice* choices, MtProperty::Func func,
                      MtProperty::Func func2, u32 arg5);

    Item* mpItems[256];
    u32 mItemNum;
    char unk418[0x2044];
};

#endif
