#include "engine/cPrimObj.h"

cPrimObj::MyDTI cPrimObj::DTI("cPrimObj", dtiOf<MtObject>(), sizeof(cPrimObj));

MT_NEW_INSTANCE(cPrimObj)
