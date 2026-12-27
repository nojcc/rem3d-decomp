// The file's static initialiser is not written yet: it also registers rGeometry2::cGeometry and
// rGeometry2::cGeometryArray.
#include "engine/rGeometry2.h"

#include "engine/MtPropertyList.h"
#include "engine/MtStream.h"
#include "engine/Unk001e6d3c.h"
#include "engine/rGeometry2Group.h"

MT_NEW_INSTANCE(rGeometry2)

// The original calls the list's add function here. The compiler keeps the call once the file has the
// property lists of the other two classes too.
#ifdef NON_MATCHING
void rGeometry2::vf10(MtPropertyList* list) {
    cResource::vf10(list);
    list->FUN_002234b8(MtProperty(this, "mMagic", &mMagic, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mVersion", &mVersion, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mpGeometry", &mpGeometry, MtProperty::ATTR_READ_ONLY));
    list->FUN_002234b8(MtProperty(this, "mpParentResource", "resource", &mpParentResource,
                                  MtProperty::ATTR_READ_ONLY | MtProperty::ATTR_GROUP, 0));
}
#endif

bool rGeometry2::vf2C(MtStream& stream) {
    vf3C();
    mMagic = 0x326f6567; // "geo2"
    mVersion = 0x0bfb81a4;
    stream.vf34(&mMagic, sizeof(mMagic));
    stream.vf34(&mVersion, sizeof(mVersion));
    if (mMagic != 0x326f6567 || mVersion != 0x0bfb81a4) {
        return false;
    }
    Unk001e6d3c reader;
    return reader.FUN_001e6d3c(stream, 0, this, 0);
}

void rGeometry2::vf3C() {
    if (mpGeometry) {
        delete mpGeometry;
        mpGeometry = 0;
    }
}

rGeometry2::~rGeometry2() {
    vf3C();
}
