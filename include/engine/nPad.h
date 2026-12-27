#ifndef ENGINE_N_PAD_H
#define ENGINE_N_PAD_H

#include "engine/MtObject.h"

namespace nPad {

class AccReader : public MtObject {
    MT_CLASS(AccReader)

    AccReader();
    virtual ~AccReader();
    void FUN_0046df88(); // probably reads the accelerometer

    char unk04[0xac];
};

class GyroReader : public MtObject {
    MT_CLASS(GyroReader)

    GyroReader();
    virtual ~GyroReader();
    void FUN_0046d5d8(); // probably reads the gyroscope

    char unk04[0x15a4];
};

} // namespace nPad

#endif
