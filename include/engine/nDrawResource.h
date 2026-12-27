#ifndef ENGINE_N_DRAW_RESOURCE_H
#define ENGINE_N_DRAW_RESOURCE_H

#include "engine/MtObject.h"

namespace nDraw {

class Resource;

} // namespace nDraw

// Probably what deletes a resource once the frame that uses it is over.
class Unk008be7d8 {
  public:
    static Unk008be7d8* mpInstance; // the only one; not volatile
    static Unk008be7d8* getInstance() {
        return mpInstance;
    }

    void FUN_0069e9fc(nDraw::Resource* resource); // probably keeps it until then
};

extern s32 DAT_008bfd2c; // probably the number of the frame

namespace nDraw {

// The base of what is drawn with. It counts who holds it.
class Resource : public MtObject {
    MT_CLASS(Resource)

    Resource();
    virtual ~Resource() {
    }
    virtual void vf10(MtPropertyList* list);

    void FUN_006023ec();                           // probably adds a holder
    void FUN_006023f4(const void* data, u32 size); // probably sets mCRC from data
    void FUN_006024dc();                           // probably takes a holder away, and deletes after the last
    void FUN_00602554(u32 value);                  // does nothing: the setter of properties that are only read

    s32 mRefFrame; // the last frame that uses it
    s32 mRefCount;
    u32 mCRC;
};

} // namespace nDraw

#endif
