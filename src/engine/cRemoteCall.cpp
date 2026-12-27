#include "engine/cRemoteCall.h"

cRemoteCall::MyDTI cRemoteCall::DTI("cRemoteCall", dtiOf<MtObject>(), sizeof(cRemoteCall));

cRemoteCall::cRemoteCall() : unk04(0) {
}
