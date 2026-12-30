#include "engine/MtVector.h"
#include "game/Unk005f2150.h"

namespace mercs {

// The copies of getValue() that the image holds out of line. That these are this type's is shown by their code: each
// is, byte for byte, the member compiled by itself, with the length compared through references.
template f32 Unk005f2150<f32>::getValue() const;
template MtVector3 Unk005f2150<MtVector3>::getValue() const;

} // namespace mercs
