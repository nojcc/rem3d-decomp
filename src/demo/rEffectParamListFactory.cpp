#include "demo/rEffectParamList.h"

namespace app {

// In a file of its own, probably as in the original: in rEffectParamList.cpp the compiler inlines the constructor
// into newInstance, and the original calls it.
MT_NEW_INSTANCE(rEffectParamList::EffectParam)

} // namespace app
