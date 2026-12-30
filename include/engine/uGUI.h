#ifndef ENGINE_U_GUI_H
#define ENGINE_U_GUI_H

#include "engine/MtArray.h"
#include "engine/MtString.h"
#include "engine/cGUIObject.h"
#include "engine/rGUI.h"
#include "engine/uCoord.h"

class Draw;
class cDraw;
class cGUIInstance;
class cGUIVariable;

struct Unk00475634;

// A step of a flow, as a uGUI follows it; what slot 0x84 returns.
struct Unk006f0994 {
    u32 unk0; // probably its number
    u32 unk4; // its type, which picks the slot that runs it
    u32 unk8;
    // What the step leads to, by its type.
    union {
        Unk006f0994* next; // type 0
        u32 entry;         // type 2: the number of its entry in uGUI::unk114
        Unk00475634* call; // type 5
    };
};

// An action of a step: what slot 0x98 takes. Only its size is known from uGUI's own code.
struct Unk00476374 {
    u32 unk0[4];
};

// What unk8 of an entry below points at.
struct Unk004751c8 {
    u32 unk0;
    u32 unk4; // the frame it ends at, if unk14 is 0
    u32 unk8;
    u32 unkC;
    u32 unk10;          // the number of actions at unk20
    u32 unk14;          // how it ends
    u32 unk18;          // the frame it ends at, if unk14 is 1
    Unk006f0994* unk1C; // the step that follows
    Unk00476374* unk20;
};

// What slots 0x9C and 0xA0 take.
struct Unk00474320 {
    u32 unk0; // the number of objects at unk4
    cGUIObject::Unk64* unk4;
    Unk004751c8* unk8;
};

// What unkC of a step of type 5 points at: a call of other steps.
struct Unk00475634 {
    Unk006f0994* unk0; // what is called
    Unk006f0994* unk4; // where it goes on afterwards
};

// A unit that shows a GUI layout.
class uGUI : public uCoord {
    MT_CLASS(uGUI)

    uGUI();
    virtual ~uGUI();

    virtual void vf10(MtPropertyList* list);
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf2C(cDraw* context);
    virtual const char* getName(); // the file name of the layout
    // The virtual functions this class adds.
    // The original has zero in the slots of vf50 and vf60: nothing is known of their bodies.
    virtual void vf50();
    virtual void vf54(Draw* context);       // draws
    virtual void vf58(Draw* context);       // draws
    virtual void vf5C(cResource* resource); // sets mpResource
    virtual void vf60();
    virtual void vf64(bool play);         // sets the property Play
    virtual void vf68(u32 no, u32 value); // empty; told of an event of the layout's root
    virtual void vf6C();                  // empty
    virtual void vf70();
    virtual void* vf74(u32 size); // allocates
    virtual void vf78(void* p);   // frees
    // Told of a change of step; empty here.
    virtual void vf7C(Unk006f0994* step, Unk006f0994* previous);
    virtual void vf80(Unk006f0994* step, bool tell); // goes to the step
    virtual Unk006f0994* vf84() const {
        return unk130;
    }
    // vf88, vf8C, vf94 and vfA4 to vfAC run the step of types 0, 1, 2 and 3 to 5.
    virtual bool vf88(Unk006f0994* step);
    virtual bool vf8C(Unk006f0994* step);
    virtual void vf90(cGUIInstance* instance); // sets up the instance and its descendants
    virtual bool vf94(Unk006f0994* step);
    virtual void vf98(const Unk00476374* action);
    virtual void vf9C(const Unk00474320* entry, bool first);
    virtual bool vfA0(const Unk00474320* entry);
    virtual bool vfA4(Unk006f0994* step);
    virtual bool vfA8(Unk006f0994* step);
    virtual bool vfAC(Unk006f0994* step);

    void FUN_0047591c(f32 delta);                       // runs the steps and advances by delta frames
    cGUIVariable* FUN_006f0944(u32 id) const;           // finds a variable
    cGUIInstance* FUN_004756ac(cGUIInstance* instance); // a copy of an instance and what is under it
    void FUN_00474b10(cGUIInstance* instance);          // puts an instance under the root
    // The instance with the id, or null. The second argument is not used.
    cGUIInstance* FUN_006f091c(u32 id, bool arg1) const;
    // The step with the number. The function has no address: the name is ours.
    Unk006f0994* findStep(u32 id) const {
        if (mpResource) {
            Unk006f0994* steps = mpResource->mpData->unkA8;
            for (u32 i = 0; i < mpResource->mpData->unk40; i++, steps++) {
                if (steps->unk0 == id) {
                    return steps;
                }
            }
        }
        return 0;
    }

    // Sets or clears a bit of mFlag. The name is ours.
    void setFlag(u32 flag, bool on) {
        if (on) {
            mFlag |= flag;
        } else {
            mFlag &= ~flag;
        }
    }
    // Bit 0x400 of mFlag. The name is ours.
    bool isFlag400() const {
        return mFlag & 0x400 ? true : false;
    }
    // The frames a second the layout was made for. The name is ours.
    f32 getFrameRate() const {
        return unk11C;
    }

    // The accessors of the properties.
    void FUN_004743bc(u32 priority);    // Priority
    void FUN_00474c04(bool dualScreen); // DualScreen
    void FUN_00475690(bool on);         // VirtualScreen
    void FUN_00475874(bool on);         // UseViewInstance
    void FUN_0047635c(bool wait);       // Wait

    cResource* FUN_006f0938() const {
        return mpResource;
    }
    u32 FUN_006f0930() const {
        return unk15C;
    }
    bool FUN_006f0b0c() const { // Play
        return mFlag & 0x1 ? true : false;
    }
    bool FUN_006f0b18() const { // Wait
        return mFlag & 0x2 ? true : false;
    }
    bool FUN_006f099c() const { // VirtualScreen
        return mFlag & 0x4 ? true : false;
    }
    bool FUN_006f0ab0() const { // UseViewInstance
        return mFlag & 0x8 ? true : false;
    }
    bool FUN_006f0984() const { // DualScreen
        return mFlag & 0x10000 ? true : false;
    }

    rGUI* mpResource;
    cGUIInstance* unkF4;  // probably the root of the layout's instances
    cGUIInstance** unkF8; // the instances of the layout, made with vf74 and freed with vf78
    MtArray unkFC;        // the property Variable
    u32 unk110;
    Unk00474320* unk114;
    cGUIObject::Unk64* unk118;
    f32 unk11C;
    f32 unk120;
    f32 unk124; // unk120 as it was before the last update
    f32 unk128; // the frames since the step was entered
    f32 unk12C; // unk128 as it was before the last update
    Unk006f0994* unk130;
    u32 unk134;
    Unk006f0994* unk138[8]; // the steps to return to; unk134 counts them
    u32 mFlag;
    u32 unk15C; // the property Priority
    u32 unk160;
    u32 unk164[2];
};

// A uGUI that follows the flows of its resource.
class uGUIScheduler : public uGUI {
    MT_CLASS(uGUIScheduler)

    virtual void vf10(MtPropertyList* list);
    virtual void vf5C(cResource* resource);

    void FUN_00216d64(u32 id); // FlowId
    u32 FUN_006c281c() const {
        Unk006f0994* p = vf84();
        return p ? p->unk0 : -1;
    }
};

class uGUISubtitles : public uGUI {
    MT_CLASS(uGUISubtitles)

    uGUISubtitles() : unk16C(0), unk170(-1) {
        unk858[0] = '\0';
        for (u32 i = 0, num = 21; i < num; i++) {
            unk174[i].unk50 = this;
        }
    }
    virtual void vf10(MtPropertyList* list);
    virtual void vf70();

    class Subtitles : public MtObject {
        MT_CLASS(Subtitles)

        Subtitles() : unk04(0), unk08(-1), unk0C(1), unk50(0) {
            unk0D[0] = '\0';
        }
        virtual void vf10(MtPropertyList* list);

        // The accessors of the properties.
        void FUN_002172f4(bool visible);
        void FUN_00217400(const MtString& name); // IndexName
        s8 FUN_006c28f8() const {                // Visible
            return unk0C;
        }
        const char* FUN_006c2900() const {
            return unk0D;
        }

        u32 unk04; // the property Language
        s32 unk08;
        s8 unk0C;
        char unk0D[0x40];
        uGUISubtitles* unk50; // the unit it belongs to
    };

    // The accessors of the properties.
    void FUN_00217170(u32 id);               // MessageInstanceId
    void FUN_00217178(const MtString& path); // MessageResourcePath
    u32 FUN_006c283c() const {
        return unk170;
    }
    const char* FUN_006c2844() const {
        return unk858;
    }

    cResource* unk16C; // the resource of the messages
    u32 unk170;        // the property MessageInstanceId
    Subtitles unk174[21];
    char unk858[0x40]; // the property MessageResourcePath
};

#endif
