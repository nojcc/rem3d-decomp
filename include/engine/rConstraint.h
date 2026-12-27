#ifndef ENGINE_R_CONSTRAINT_H
#define ENGINE_R_CONSTRAINT_H

#include "engine/cResource.h"

class rConstraint : public cResource {
    MT_CLASS(rConstraint)

    rConstraint();
    virtual ~rConstraint();

    char unk60[8];
};

#endif
