#include "game/uMercePunisher.h"
#include "game/uMercePunisherThink.h"

namespace mercs {

MT_NEW_INSTANCE(uMercePunisherRed)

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
