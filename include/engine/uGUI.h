#ifndef ENGINE_U_GUI_H
#define ENGINE_U_GUI_H

#include "engine/MtArray.h"
#include "engine/MtString.h"
#include "engine/cResource.h"
#include "engine/uCoord.h"

// What slot 0x84 of uGUI returns; only its first word is known to be read.
struct Unk006f0994 {
    u32 unk0;
};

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
    virtual Unk006f0994* vf84() const {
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
    Unk006f0994* unk130;
    u32 unk134;
    u32 unk138[8];
    u32 mFlag;
    u32 unk15C; // the property Priority
    u32 unk160;
    u32 unk164[2];
};

// A uGUI that follows the flows of its resource.
class uGUIScheduler : public uGUI {
    MT_CLASS(uGUIScheduler)

    virtual void vf10(MtPropertyList* list);

    void FUN_00216d64(u32 id); // FlowId
    u32 FUN_006c281c() const {
        Unk006f0994* p = vf84();
        return p ? p->unk0 : -1;
    }
};

class uGUISubtitles : public uGUI {
    MT_CLASS(uGUISubtitles)

    virtual void vf10(MtPropertyList* list);

    class Subtitles : public MtObject {
        MT_CLASS(Subtitles)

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
