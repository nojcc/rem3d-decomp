#include "game/uMercePunisher.h"
#include "game/uMercePunisherThink.h"

namespace mercs {

// The resources that a uMercePunisherRed loads.
extern const Unk004e8b24Entry DAT_008ac9d4[16];

MT_NEW_INSTANCE(uMercePunisherRed)

Unk004e8b24List uMercePunisherRed::vf70() const {
    Unk004e8b24List list;
    list.begin = DAT_008ac9d4;
    list.end = DAT_008ac9d4 + 16;
    return list;
}

cMercePunisherStateBaseNet* uMercePunisher::FUN_0050ab8c() {
    MtVector3 pos = getUnk1128();
    cMercePunisherStateBaseNet* net = &unk13BC;
    net->unk04.FUN_00545ae0(pos);
    f32 direction = unk1124;
    net->unk0A.set(direction);
    static_cast<uMercePunisherThink*>(unk1220)->FUN_005242a0(net);
    return net;
}

} // namespace mercs
