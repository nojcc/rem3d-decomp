#include "game/uEnemyThink.h"

namespace mercs {

MtObject* uEnemyThink::MyDTI::newInstance() const {
    return 0;
}

void uEnemyThink::vf10(MtPropertyList* list) {
    uCallThink::vf10(list);
}

uEnemyThink::~uEnemyThink() {
}

} // namespace mercs
