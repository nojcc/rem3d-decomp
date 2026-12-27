#ifndef ENGINE_S_MOUSE_H
#define ENGINE_S_MOUSE_H

#include "engine/cSystem.h"

class sMouse : public cSystem {
    MT_CLASS(sMouse)

  public:
    static sMouse* mpInstance; // not volatile, unlike the pointers MT_SINGLETON declares
    static sMouse* getInstance() {
        return mpInstance;
    }

    // The state of one mouse, named after its constructor.
    struct Unk0061c69c {
        Unk0061c69c();

        u32 unk0[2];
        bool unk8;
        u32 unkC; // unkC to unk14 are cleared by every update
        u32 unk10;
        u32 unk14;
        u32 unk18;    // probably the buttons held
        u32 unk1C;    // unk18 at the last update
        u32 unk20;    // probably the buttons just pressed
        u32 unk24;    // probably the buttons just released
        u32 unk28;    // the buttons that changed
        u32 unk2C;    // probably the buttons pressed or repeating
        u64 unk30[8]; // when each button was pressed or last repeated
    };

    sMouse();
    virtual ~sMouse();
    virtual void vf10(MtPropertyList* list);
    virtual void vf1C(); // the update

    Unk0061c69c unk18[1];
    bool unk88;
    bool unk89;
    bool mActive;
    u32 mRepeatStartTime; // milliseconds
    u32 mRepeatTime;      // milliseconds
    f32 unk94;
};

#endif
