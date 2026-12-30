#ifndef ENGINE_R_VERTICES_H
#define ENGINE_R_VERTICES_H

#include "engine/cResource.h"

// A file of points, declared as far as its users need. The names of the members and of the structure are ours.
class rVertices : public cResource {
    MT_CLASS(rVertices)

    // What the file holds, declared by the users that read it.
    struct Vertex;

    Vertex* mpVertex;
    u32 unk64;
    u32 mVertexNum;
    u32 unk6C;
};

#endif
