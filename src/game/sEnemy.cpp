#include "game/sEnemy.h"
#include "engine/MtNew.h"
#include "engine/sMain.h"
#include "game/FrameTime.h"
#include "game/classId.h"
#include "game/sCharaBase.h"
#include "game/sNetworkManage.h"
#include "game/uEnemyBase.h"
#include "game/uMerceEnemy.h"
#include "game/uPlayer.h"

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

// Whether nothing about the character's flags keeps enemies from noticing it. The name is ours.
static inline bool isNoticeable(const uCharaBase* chara) {
    return !chara->unkCB0.test(1) && !chara->unkCB0.test(0) && !chara->unkCB0.test(5) && !chara->unkCB0.test(6) &&
           !chara->unkCB0.test(8) && !chara->unkCB0.test(9);
}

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

void sEnemy::FUN_005702d0(Unk00899590<uEnemyBase>* link) {
    if (unk40.find(link) == Unk00899464<uEnemyBase>::sNone) {
        unk40.pushBack(link);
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

void sEnemy::FUN_0057086c(Unk00899590<uEnemyBase>* link) {
    if (unk5C.size() < mThinkCharaMax && sNetworkManage::getInstance()->FUN_005e35cc()) {
        for (Unk00899464<uEnemyBase>::Iterator it = unk5C.begin(); it != unk5C.end(); ++it) {
            if (*it == link->get()) {
                return;
            }
        }
        unk5C.pushBack(link);
        if (sNetworkManage::getInstance()->FUN_005e37fc()) {
            if (link->get()->mpTarget == sNetworkManage::getInstance()->FUN_005e3894(0)) {
                for (s32 i = 0; i < mThinkNetHostMax; i++) {
                    if (!unk70[i]) {
                        unk70[i] = link->get();
                        break;
                    }
                }
            } else if (link->get()->mpTarget == sNetworkManage::getInstance()->FUN_005e3894(1)) {
                for (s32 i = 0; i < mThinkNetGestMax; i++) {
                    if (!unk74[i]) {
                        unk74[i] = link->get();
                        break;
                    }
                }
            }
        }
    }
}

#ifdef NON_MATCHING
// NON_MATCHING: the original puts the 0 that unlinking stores in a register before it looks at what was found, and
// uses lr in the loops, where this saves two more registers. 20 words of 78 differ.
void sEnemy::FUN_005709c8(Unk00899590<uEnemyBase>* link) {
    Unk00899464<uEnemyBase>::Iterator it = unk5C.find(link);
    if (it != Unk00899464<uEnemyBase>::sNone) {
        unk5C.erase(it);
    }
    if (sNetworkManage::getInstance()->FUN_005e37fc()) {
        // Frees the first place that holds the link's enemy, or one with the first flag set.
        for (s32 i = 0; i < mThinkNetHostMax; i++) {
            if (unk70[i] && (unk70[i]->getSerialID() == link->get()->getSerialID() || unk70[i]->isFlag(1))) {
                unk70[i] = nullptr;
                break;
            }
        }
        for (s32 i = 0; i < mThinkNetGestMax; i++) {
            if (unk74[i] && (unk74[i]->getSerialID() == link->get()->getSerialID() || unk74[i]->isFlag(1))) {
                unk74[i] = nullptr;
                break;
            }
        }
    }
}
#endif

void sEnemy::FUN_00570b00(u32 player, u32 enemy) {
    if (player < 2) {
        unkA4[player] = enemy;
    }
}

void sEnemy::FUN_00570b10() {
    if (mThinkNetGestMax && unk74) {
        delete[] unk74;
        unk74 = 0;
        unk74 = new ((Unk00722300())) uEnemyBase*[mThinkNetGestMax];
    }
}

void sEnemy::FUN_00570b50() {
    if (mThinkNetHostMax && unk70) {
        delete[] unk70;
        unk70 = 0;
        unk70 = new ((Unk00722300())) uEnemyBase*[mThinkNetHostMax];
    }
}

bool sEnemy::FUN_00570b90(u32 player, u32 enemy, bool flag) {
    bool result = false;
    if (unk9C[player] == -1 || unk9C[player] == enemy) {
        uCharaBase* chara = DAT_008d5938->FUN_004ecb48(player);
        if (chara && isPlayerId(chara->FUN_006fc83c())) {
            bool inStatus2 = static_cast<uPlayer*>(chara)->mActiveStatus == 2;
            if (!(inStatus2 && !flag) && isNoticeable(chara)) {
                result = true;
            }
        }
    }
    return result;
}

bool sEnemy::FUN_00570ed8(u32 player, u32 enemy) {
    bool result = false;
    if (unkA4[player] == -1 || unkA4[player] == enemy) {
        uCharaBase* chara = DAT_008d5938->FUN_004ecb48(player);
        if (chara && isPlayerId(chara->FUN_006fc83c()) && isNoticeable(chara)) {
            result = true;
        }
    }
    return result;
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

#ifdef NON_MATCHING
// Counts a time in frames down, and returns whether it had run out before. The name is ours.
static inline bool countDown(f32* time) {
    if (*time > 0.0f) {
        *time -= sMain::getInstance()->mDeltaTime;
        if (*time <= 0.0f) {
            *time = 0.0f;
        }
        return false;
    }
    return true;
}

// NON_MATCHING: the original stores cRemoteCall's vtable as the call goes out of scope. It would with a body in that
// class's destructor that does nothing, but an empty one leaves the store out.
void sEnemy::vf1C() {
    u32 count = 0;
    for (Unk00899464<uEnemyBase>::Iterator it = unk1C.begin(); it != unk1C.end(); ++it) {
        if (getIdKind((*it)->getDTI()->mID) != ID_PLAGA) {
            if (mLodHigMaxNum < ++count) {
                break;
            }
        }
    }
    unk34 = 0;
    unk3C = 0;
    FUN_00571fd4();
    if (sMain::getInstance()->isPaused()) {
        return;
    }

    if (unk40.begin() != unk40.end()) {
        uEnemyBase* enemy = *unk40.begin();
        if (enemy->unkD34 & 0x10) {
            enemy->FUN_004f20c8(4);
            enemy->FUN_004f20c8(8);
            enemy->FUN_004f20c8(0x10);
            Unk00899464<uEnemyBase>::Iterator found = unk40.find(&enemy->unkE3C);
            if (found != Unk00899464<uEnemyBase>::sNone) {
                unk40.erase(found);
            }
        } else if (enemy->unkD34 & 4) {
            enemy->FUN_004f1fb8();
            static_cast<uMerceEnemy*>(enemy)->FUN_004f1e90(8);
        }
    }

    if (unk108 > 0.0f) {
        unk108 -= sMain::getInstance()->mDeltaTime;
    } else {
        if (unk104.get() && sNetworkManage::getInstance()->FUN_005e37fc() &&
            sNetworkManage::getInstance()->FUN_005e35cc()) {
            cNetEnemySync::cEnemySyncData data;
            u32 num = unk5C.size();
            data.mDataSize = unk5C.size();
            Unk00899464<uEnemyBase>::Iterator it = unk5C.begin();
            for (u32 i = 0; i < num; i++, ++it) {
                data.mSerialID[i] = (*it)->unkCBC;
            }
            unk104->FUN_0025e3c0(unk104->unk2C, data, 4);
        }
        unk108 = 5.0f;
    }

    if (sNetworkManage::getInstance()->FUN_005e35cc()) {
        FUN_0057109c();
        for (Unk00899464<uEnemyBase>::Iterator it = unk5C.begin(); it != unk5C.end(); ++it) {
            if (it.getLink() == Unk00899464<uEnemyBase>::sNone.getLink()) {
                break;
            }
            (*it)->FUN_004f2f6c();
        }
        if (unk5C.size() < mThinkCharaMax && countDown(&unk88)) {
            FUN_00570c30();
        }
    }

    for (Unk00899464<Unk008919e0>::Iterator it = unkB0.begin(); it != unkB0.end(); ++it) {
        if (it.mpLink == Unk00899464<uEnemyBase>::sNone.mpLink) {
            break;
        }
        Unk008919e0* wait = *it;
        if (wait->unk1C > 0.0f) {
            wait->unk1C -= toSeconds(sMain::getInstance()->mDeltaTime);
        } else {
            wait->unk18 = -1;
            wait->unk1C = 0.0f;
            sEnemy::getInstance()->FUN_00571224(&wait->unk04);
        }
    }

    if (unk10C > 0.0f) {
        unk10C -= toSeconds(sMain::getInstance()->mDeltaTime);
    } else {
        if (sNetworkManage::getInstance()->FUN_005e37fc() && sNetworkManage::getInstance()->FUN_005e35cc()) {
            Unk00899464<uEnemyBase>::Iterator it = unk5C.begin();
            u32 num = unk5C.size();
            if (unk110 >= num) {
                unk110 = 0;
            }
            for (u32 i = 0; i < num; i++, ++it) {
                if (unk110 == i) {
                    (*it)->FUN_004ef72c();
                }
            }
            unk110++;
        }
        unk10C = 1.0f;
    }
}
#endif

void sEnemy::FUN_00571e50(Unk00899590<uEnemyBase>* link) {
    unk1C.pushBack(link);
}

void sEnemy::FUN_00571e74(Unk00899590<uEnemyBase>* link) {
    Unk00899464<uEnemyBase>::Iterator it = unk1C.find(link);
    if (it != Unk00899464<uEnemyBase>::sNone) {
        unk1C.erase(it);
    }
}

} // namespace mercs
