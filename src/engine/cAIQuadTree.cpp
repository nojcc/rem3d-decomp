#include "engine/cAIQuadTree.h"

cAIQuadTree::~cAIQuadTree() {
    if (unk80) {
        DTI.getAllocator()->free(unk80);
        unk80 = 0;
    }
}
