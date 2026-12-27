#ifndef ENGINE_U_GUI_H
#define ENGINE_U_GUI_H

#include "engine/MtArray.h"
#include "engine/cResource.h"
#include "engine/uCoord.h"

class cGUIInstance;

// A unit that shows a GUI layout.
class uGUI : public uCoord {
    MT_CLASS(uGUI)

    uGUI();

    virtual void vf10(MtPropertyList* list);
    virtual const char* getName(); // the file name of the layout
    // The virtual functions this class adds. Where a function takes arguments that are not yet established, it is
    // declared with none.
    virtual void vf50() {
    } // removed from every vtable in the image
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C(cResource* resource); // sets mpResource
    virtual void vf60() {
    } // removed from every vtable in the image
    virtual void vf64(bool play); // sets the property Play
    virtual void vf68();          // empty
    virtual void vf6C();          // empty
    virtual void vf70();
    virtual void* vf74(u32 size); // allocates
    virtual void vf78(void* p);   // frees
    virtual void vf7C();          // empty
    virtual void vf80();
    virtual cGUIInstance* vf84() { // probably the root of the layout's instances
        return unk130;
    }
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual u32 vfA4();
    virtual void vfA8();
    virtual void vfAC();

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

    cResource* mpResource; // an rGUI
    u32 unkF4;
    u32 unkF8;
    MtArray unkFC; // the property Variable
    u32 unk110;
    u32 unk114;
    u32 unk118;
    f32 unk11C;
    f32 unk120;
    u32 unk124[3];
    cGUIInstance* unk130;
    u32 unk134;
    u32 unk138[8];
    u32 mFlag;
    u32 unk15C; // the property Priority
    u32 unk160;
    u32 unk164[2];
};

// Only the size and the place in the hierarchy are declared.
class uGUIScheduler : public uGUI {
    MT_CLASS(uGUIScheduler)
};

class uGUISubtitles : public uGUI {
    MT_CLASS(uGUISubtitles)

    class Subtitles : public MtObject {
        MT_CLASS(Subtitles)

        char unk04[0x4c];
        uGUISubtitles* unk50; // the unit it belongs to
    };

    u32 unk16C; // a resource is released from it
    s32 unk170;
    Subtitles unk174[21];
    bool unk858;
    char unk859[0x898 - 0x859];
};

#endif
