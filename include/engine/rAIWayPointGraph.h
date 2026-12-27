#ifndef ENGINE_R_AIWAY_POINT_GRAPH_H
#define ENGINE_R_AIWAY_POINT_GRAPH_H

#include "engine/cResource.h"

class rAIWayPointGraph : public cResource {
    MT_CLASS(rAIWayPointGraph)

    class Link : public MtObject {
        MT_CLASS(Link)

        virtual void vf10(MtPropertyList* list);

        Link() {
            unk04 = 0;
            unk08 = 0;
            unk0C = 0;
            unk06 = 0;
            unk10 = 0;
            unk14 = 0.0f;
            unk18 = 0.0f;
        }

        u16 unk04;
        u16 unk06;
        u32 unk08;
        u32 unk0C;
        u8 unk10;
        f32 unk14;
        f32 unk18;
    };

    char unk60[0x18];
};

#endif
