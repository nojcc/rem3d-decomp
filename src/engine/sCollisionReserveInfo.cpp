// What is reserved for the next update. One static initialiser registers these classes; it is not here yet.
#include "engine/sCollision.h"

MT_NEW_INSTANCE(sCollision::cSbcRegistReserveInfo)
MT_NEW_INSTANCE(sCollision::cSbcMoveReserveInfo)
MT_NEW_INSTANCE(sCollision::cSbcMoveReserveInfoAll)
MT_NEW_INSTANCE(sCollision::cSbcMoveResetReserveInfo)
MT_NEW_INSTANCE(sCollision::cSbcMoveResetReserveInfoAll)

sCollision::cSbcRegistReserveInfo::~cSbcRegistReserveInfo() {
    releaseResource(unk04);
}

sCollision::cSbcMoveReserveInfo::~cSbcMoveReserveInfo() {
}

sCollision::cSbcMoveReserveInfoAll::~cSbcMoveReserveInfoAll() {
}

sCollision::cSbcMoveResetReserveInfo::~cSbcMoveResetReserveInfo() {
}

sCollision::cSbcMoveResetReserveInfoAll::~cSbcMoveResetReserveInfoAll() {
}

MT_ARRAY_DELETE_OUT_OF_LINE(sCollision::cSbcMoveReserveInfo)
MT_ARRAY_DELETE_OUT_OF_LINE(sCollision::cSbcRegistReserveInfo)
MT_ARRAY_DELETE_OUT_OF_LINE(sCollision::cSbcMoveReserveInfoAll)
