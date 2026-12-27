#ifndef NEX_UNK0039B810_H
#define NEX_UNK0039B810_H

#include "types.h"

namespace nn {
namespace nex {

// Probably a date and time of NEX, packed from the second in the low bits up to the year.
class Unk0039b810 {
  public:
    Unk0039b810(s32 year, s32 month, s32 day, s32 hour, s32 minute, s32 second);

    u64 unk0;
};

// Each file that includes this has its own copy. Probably the latest date the type holds.
static const Unk0039b810 sUnk0039b810Max(9999, 12, 31, 23, 59, 59);

} // namespace nex
} // namespace nn

#endif
