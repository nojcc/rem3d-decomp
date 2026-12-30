#ifndef ENGINE_C_AI_SV_NAV_PATH_FINDING_H
#define ENGINE_C_AI_SV_NAV_PATH_FINDING_H

#include "engine/MtVector.h"
#include "engine/cAISvPathFinding.h"

// A service that finds paths over a navigation mesh. Only what the walk reads is declared, and the names of the
// parts and members are ours.
class cAISvNavPathFinding : public cAISvPathFinding {
    MT_CLASS(cAISvNavPathFinding)

    // One polygon of the mesh.
    struct Polygon {
        char unk00[8];
        const u16* unk08; // the numbers of its corners
        char unk0C[4];
    };

    MtVector3 getVertex(u32 no) const {
        if (no <= unk58) {
            return unk5C[no];
        }
        return DAT_008edab0;
    }
    const Polygon* getPolygon(u32 no) const {
        return no <= unk5A ? &unk60[no] : 0;
    }

    u16 unk58; // how many corners
    u16 unk5A; // how many polygons
    const MtVector3* unk5C;
    const Polygon* unk60;
    char unk64[0x20];
};

#endif
