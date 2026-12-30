#include "engine/cResource.h"

#include "engine/sResource.h"

cResource::~cResource() {
}

void cResource::FUN_00697924() {
    sResource::mpInstance->FUN_006a4cac(this);
}

void cResource::FUN_00697960() {
    sResource::mpInstance->vf3C(this);
}
