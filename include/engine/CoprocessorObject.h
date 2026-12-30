#ifndef ENGINE_COPROCESSOR_OBJECT_H
#define ENGINE_COPROCESSOR_OBJECT_H

#include "engine/MtObject.h"

// Probably the base of the pieces of work that are handed to a coprocessor. The size is the registered one.
class CoprocessorObject : public MtObject {
    MT_CLASS(CoprocessorObject)

    CoprocessorObject();
    virtual ~CoprocessorObject();
    virtual void vf10(MtPropertyList* list);
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;

    // Sets mBehavior. The name is ours.
    void setUnk404(u32 value);

    char unk04[0x400];
    u32 mBehavior;
    u32 mSizeLS;
    char unk40C[0x478];
};

#endif
