#include "game/sEnemy.h"
#include "engine/MtNew.h"
#include "game/uEnemyBase.h"

namespace mercs {

// Declared only: the file's static initialiser, which sets them, is not written.
extern template class Unk00899720<sEnemy>;
extern template Unk00899464<uEnemyBase>::Iterator Unk00899464<uEnemyBase>::sNone;

// NON_MATCHING: the original also stores Unk00899554's vtable into the link. It would with a body in that class's
// destructor that does nothing, but an empty one leaves the store out. 19 words against 23.
#ifdef NON_MATCHING
sEnemy::Unk008919e0::~Unk008919e0() {
}
#endif

sEnemy::sEnemy() : unk70(0), unk74(0) {
    unk1C.clear();
    mLodHigMaxNum = 4;
    unk34 = 0;
    mLodMidMaxNum = 3;
    unk3C = 0;
    unk40.clear();
    unk54 = 0;
    mThinkCharaMax = 3;
    unk78 = 0;
    mThinkNetHostMax = 1;
    unk80 = 0;
    mThinkNetGestMax = 1;
    unk70 = new ((Unk00722300())) uEnemyBase*[mThinkNetHostMax];
    unk74 = new ((Unk00722300())) uEnemyBase*[mThinkNetGestMax];
    clearThink();
    unk88 = 0.0f;
    unk8C = 0.0f;
    unk90 = 0;
    unk94 = 0;
    mPlagaCount = 0;
    unk9C[0] = -1;
    unk9C[1] = -1;
    unkA4[0] = -1;
    unkA4[1] = -1;
    unkAC = 0;
    unkB0.clear();
    unk104.reset(new (16) cNetEnemySync);
    unk108 = 0.0f;
    unk10C = 0.0f;
    unk110 = 0;
}

sEnemy::~sEnemy() {
    if (unk70) {
        delete[] unk70;
        unk70 = 0;
    }
    if (unk74) {
        delete[] unk74;
        unk74 = 0;
    }
}

void sEnemy::vf18() {
    unk34 = 0;
    unk3C = 0;
    unk40.clear();
    clearThink();
    unk9C[0] = -1;
    unk9C[1] = -1;
    unkA4[0] = -1;
    unkA4[1] = -1;
}

void sEnemy::FUN_005702b0(u32 serial) {
    for (u32 i = 0; i < 2; i++) {
        if (unk9C[i] == serial) {
            unk9C[i] = -1;
        }
    }
}

bool sEnemy::FUN_00570328(Unk00899590<uEnemyBase>* link) {
    return unk5C.contains(link);
}

void sEnemy::FUN_00570360(u32 player, u32 enemy) {
    if (player < 2) {
        unk9C[player] = enemy;
    }
}

void sEnemy::FUN_00570370(u32 serial) {
    for (u32 i = 0; i < 2; i++) {
        if (unkA4[i] == serial) {
            unkA4[i] = -1;
        }
    }
}

void sEnemy::FUN_00570b00(u32 player, u32 enemy) {
    if (player < 2) {
        unkA4[player] = enemy;
    }
}

bool sEnemy::FUN_005712bc() {
    s32 i = 0;
    while (i < mThinkNetGestMax) {
        if (!unk74[i]) {
            return false;
        }
        i++;
    }
    return true;
}

bool sEnemy::FUN_005712f8() {
    s32 i = 0;
    while (i < mThinkNetHostMax) {
        if (!unk70[i]) {
            return false;
        }
        i++;
    }
    return true;
}

bool sEnemy::FUN_00571334() {
    s32 count = 0;
    for (Unk00899464<uEnemyBase>::Iterator it = unk5C.begin(); it != unk5C.end(); ++it) {
        count++;
        if (count >= mThinkCharaMax) {
            return true;
        }
    }
    return false;
}

bool sEnemy::FUN_0057149c() {
    bool found = false;
    for (Unk00899464<uEnemyBase>::Iterator it = unk5C.begin(); it != unk5C.end(); ++it) {
        if (it.mpLink == Unk00899464<uEnemyBase>::sNone.mpLink) {
            break;
        }
        if (it.getLink()->get()->unkD34 & 0x100) {
            return true;
        }
    }
    return found;
}

void sEnemy::FUN_005714f0() {
    for (Unk00899464<uEnemyBase>::Iterator it = unk5C.begin(); it != unk5C.end(); ++it) {
        if (it.getLink() == Unk00899464<uEnemyBase>::sNone.getLink()) {
            break;
        }
        (*it)->FUN_004f20c8(0x100);
    }
}

void sEnemy::FUN_0057153c() {
    unk88 = 30.0f;
}

void sEnemy::FUN_00571e50(Unk00899590<uEnemyBase>* link) {
    unk1C.pushBack(link);
}

} // namespace mercs
