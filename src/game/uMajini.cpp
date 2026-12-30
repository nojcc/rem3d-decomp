#include "game/uMajini.h"

#include <string.h>

namespace mercs {

MT_NEW_INSTANCE(uMajini)

uMajini::uMajini() : mpWeapon(0), unk138C(0), unk1390(0), unk13A0(0), unk1460(0), unk1570(0) {
    mDominantArm = 0;
    unk1394 = 0x80000000;
    unk1398 = 0x80000000;
    unk139C = 0;
    unk1410 = 0;
    unk1414 = 0;
    unk1418 = 0;
    unk141C = 0;
    unk1420 = 0;
    unk1424 = 0;
    memset(unk13A4, 0, sizeof(unk13A4));
    mNotAttackTimer = 0.0f;
    mNotFarAttackTimer = 0.0f;
    unk1430 = 0.0f;
    unk1434 = 0.0f;
    unk1438 = 0.0f;
    unk143C = -1.0f;
    unk1440 = 1.0f;
    unk1444 = 0;
    unk1448 = false;
    unk1449 = false;
    unk1450 = DAT_008edab0;
    unk1464 = 0.0f;
    unk13E4 = 0;
    mForcePlaga = false;
    mpPlaga = 0;
    unk13EC = 0;
    unk13F0 = FUN_004f8124(7);
    unk13F1 = FUN_004f8518(100) > 70;
    mAimOffset = MtVector3(0.0f, 20.0f, 0.0f);
    unk1578 = 0;
    mCheckRetreatRange = 130.0f;
    mCheckTurn180Angle = 140.0f;
    mCheckRunRange = 700.0f;
    mCheckSideModeRange = 500.0f;
    mCheckSideModeAngle = 45.0f;
    mCheckSideModeAngleFront = 60.0f;
    mCheckSideModeRateBack = 100;
    mCheckSideModeRateFront = 30;
    unk15A4 = 0.95f;
    unk15A8 = 0.01f;
    unk15AC = 11;
    unk15B0 = 55.0f;
    unk15B4 = 5.0f;
    unk15B8 = 0.0f;
    unk15BC = 120.0f;
    unk15C0 = 100;
    unk15D4 = 580.0f;
    unk15D8 = 760.0f;
    unk15DC = 30.0f;
    unk15E0 = 30;
    unk15E4 = 25.0f;
    unk15E8 = 400.0f;
    unk15EC = 800.0f;
    unk15F0 = 60.0f;
    unk15F4 = 30;
    unk15F8 = 30.0f;
    unk15C4 = 580.0f;
    unk15C8 = 760.0f;
    unk15CC = 60.0f;
    unk15D0 = 60;
    unk15FC = 0.0f;
    unk1600 = 120.0f;
    unk1604 = 100;
    unk1608 = 500.0f;
    unk160C = 700.0f;
    unk1610 = 60.0f;
    unk1614 = 60;
    unk1624 = 560.0f;
    unk1628 = 780.0f;
    unk1618 = 60.0f;
    unk161C = 40;
    unk1620 = 0.0f;
    unk162C = 50.0f;
    unk1630 = 20.0f;
    unk1634 = 700.0f;
    unk1638 = 60.0f;
    unk163C = 100;
    unk1588 = 500.0f;
    unk158C = 700.0f;
    unk1640 = 220.0f;
    unk1644 = 2000.0f;
    unk1648 = 60.0f;
    unk164C = 80;
    unk1650 = 0.0f;
    unk1654 = 219.0f;
    unk1658 = 120.0f;
    unk165C = 100;
    unk1660 = 50.0f;
    unk1664 = 0.0f;
    unk1668 = 370.0f;
    unk166C = 60.0f;
    unk1670 = 20;
    unk1674 = 0.0f;
    unk1678 = 370.0f;
    unk167C = 60.0f;
    unk1680 = 60;
    unk1684 = 190.0f;
    unk1688 = 1000.0f;
    unk168C = 90.0f;
    unk1690 = 100;
    unk1694 = 600.0f;
    unk1698 = 60.0f;
    unk169C = 0.9f;
    unk16A0 = 50.0f;
    unk16A4 = 250.0f;
    unk16A8 = 120.0f;
    unk16AC = 100;
    unk16B0 = 400.0f;
    unk16B4 = 600.0f;
    unk16B8 = 60.0f;
    unk16BC = 60;
    unk16C0 = 0.0f;
    unk16C4 = 120.0f;
    unk16C8 = 120;
    unk16CC = 100.0f;
    unk16D0 = 0.0f;
    unk16D4 = 200.0f;
    unk16D8 = 45.0f;
    unk16DC = 40;
    unk16E0 = 250.0f;
    unk16E4 = 0.0f;
    unk16E8 = 200.0f;
    unk16EC = 250.0f;
    unk16F0 = 350.0f;
    unk16F4 = 0.0f;
    unk16F8 = 280.0f;
    unk16FC = 70;
    unk1700 = 20;
    unk1704 = 250.0f;
    unk1708 = 150.0f;
    unk170C = 1000.0f;
    unk1710 = 5.0f;
    unk1714 = 160.0f;
    unk1718 = 300.0f;
    unk171C = 420.0f;
    unk1720 = 1.2f;
    unk1724 = 1.0f;
    unk1728 = 1.0f;
    unk172C = 0.9f;
    unk1730 = 1.0f;
    unk1738 = 0.0f;
    unk1734 = 0.0f;
}

u32 uMajini::vf94(const Unk00498bf0& hit) {
    return 2;
}

bool uMajini::vfF4() {
    return unk1444 == 2;
}

} // namespace mercs
