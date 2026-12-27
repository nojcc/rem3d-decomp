#ifndef ENGINE_C_AREA_H
#define ENGINE_C_AREA_H

#include "engine/MtObject.h"
#include "engine/Unk00267658.h"

// An area of the game, which sArea loads inside the area vf28 names. mRno, mInit and mAreaPt are named by vf10; the
// other names here are ours.
class cArea : public MtObject {
    MT_CLASS(cArea)

  public:
    cArea();
    virtual ~cArea();
    virtual void vf10(MtPropertyList* list);
    virtual bool vf18();         // probably whether loading has finished
    virtual void vf1C();         // probably initialisation
    virtual void vf20();         // probably the update
    virtual void vf24();         // probably the clean-up
    virtual const MtDTI* vf28(); // the class of the area around this one
    virtual const char* vf2C();  // the area's name

    u32 mRno;
    Unk00267658 mCriticalSection;
    bool mInit;  // set once vf1C has run
    s32 mAreaPt; // the area's place among the loaded ones
};

#endif
