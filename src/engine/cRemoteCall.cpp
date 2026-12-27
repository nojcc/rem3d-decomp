#include "engine/cRemoteCall.h"

cRemoteCall::Dti cRemoteCall::DTI("cRemoteCall", dtiOf<MtObject>(), sizeof(cRemoteCall));

cRemoteCall::cRemoteCall() : unk04(0) {
}
