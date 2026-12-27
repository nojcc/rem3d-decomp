#include "engine/cSystem.h"

cSystem::Dti cSystem::DTI("cSystem", dtiOf<MtObject>(), sizeof(cSystem), 0, 1, 0, 0);

void cSystem::operator delete(void* p) {
    DTI.getAllocator()->free(p);
}
