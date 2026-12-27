#include "engine/uFog.h"
#include "engine/MtPropertyList.h"

uFog::~uFog() {
    Unk008be824::getInstance()->FUN_0062133c(this);
}

MtObject* uFog::Dti::newInstance() const {
    return 0;
}

void uFog::vf10(MtPropertyList* list) {
    cUnit::vf10(list);
}
