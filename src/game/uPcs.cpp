#include "game/uPcs.h"

namespace mercs {

MtObject* uPcs::MyDTI::newInstance() const {
    return 0;
}

void uPcs::vf10(MtPropertyList* list) {
    cUnit::vf10(list);
}

} // namespace mercs
