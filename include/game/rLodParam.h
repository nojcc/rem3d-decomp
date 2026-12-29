#ifndef GAME_R_LOD_PARAM_H
#define GAME_R_LOD_PARAM_H

#include "engine/MtArray.h"
#include "engine/cResource.h"

namespace mercs {

// The member names that are words are the property labels with m in front.
class rLodParam : public cResource {
    MT_CLASS(rLodParam)

    class cParam : public MtObject {
        MT_CLASS(cParam)

        // The distances at which a model is swapped, in cm. The names Range, high and low are ours, after the
        // translated labels of the two properties.
        struct Range {
            f32 high; // the high model up to this distance
            f32 low;  // the low model from this distance
        };

        cParam() : unk04() {
        }
        virtual ~cParam() {
        }
        virtual void vf10(MtPropertyList* list);

        Range unk04;
    };

    virtual ~rLodParam();
    virtual void vf10(MtPropertyList* list);

    s32 mMagic;
    u32 mNum;
    MtArray mData;
    u32 unk7C;
};

} // namespace mercs

#endif
