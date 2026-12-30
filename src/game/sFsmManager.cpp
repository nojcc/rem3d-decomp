#include "game/sFsmManager.h"

// Only declared: the file's static initialiser sets them.
extern template class MtSingleton<mercs::Unk008d5820>;
extern template class MtSingleton<mercs::sFsmManager>;

namespace mercs {

template <class T> u32 sFsmManager::getFlag(u32 no) {
    return *Unk008d5820::getInstance()->find<T>()->vf40(no);
}

template <class T> void sFsmManager::setFlag(u32 value, u32 no) {
    *Unk008d5820::getInstance()->find<T>()->vf40(no) = value;
}

template <class T> u32 sFsmManager::getFlagNum() {
    return Unk008d5820::getInstance()->find<T>()->vf30();
}

void sFsmManager::FUN_004a7878(u32 num) {
}

#ifdef NON_MATCHING
// The original's constant table starts with four zero bytes and also holds the actions that another function
// registers, and the original builds the flags' entries in other stack memory than the two group ones.
void sFsmManager::vf10(MtPropertyList* list) {
    cSystem::vf10(list);
    list->FUN_002234b8(MtProperty(this, "FSM", MtProperty::TYPE_GROUP, MtProperty::ATTR_4));
    list->FUN_002234b8(MtProperty(this, "mSystemFlag", MtProperty::TYPE_U32, &sFsmManager::getFlag<System>,
                                  &sFsmManager::setFlag<System>, 0, &sFsmManager::getFlagNum<System>,
                                  &sFsmManager::FUN_004a7878));
    list->FUN_002234b8(MtProperty(this, "mCommonFlag", MtProperty::TYPE_U32, &sFsmManager::getFlag<Common>,
                                  &sFsmManager::setFlag<Common>, 0, &sFsmManager::getFlagNum<Common>,
                                  &sFsmManager::FUN_004a7878));
    list->FUN_002234b8(MtProperty(this, "mPlayerFlag", MtProperty::TYPE_U32, &sFsmManager::getFlag<Player>,
                                  &sFsmManager::setFlag<Player>, 0, &sFsmManager::getFlagNum<Player>,
                                  &sFsmManager::FUN_004a7878));
    list->FUN_002234b8(MtProperty(this, "mEnemyFlag", MtProperty::TYPE_U32, &sFsmManager::getFlag<Enemy>,
                                  &sFsmManager::setFlag<Enemy>, 0, &sFsmManager::getFlagNum<Enemy>,
                                  &sFsmManager::FUN_004a7878));
    list->FUN_002234b8(MtProperty(this, "mMissionFlag", MtProperty::TYPE_U32, &sFsmManager::getFlag<Mission>,
                                  &sFsmManager::setFlag<Mission>, 0, &sFsmManager::getFlagNum<Mission>,
                                  &sFsmManager::FUN_004a7878));
    list->FUN_002234b8(MtProperty(this, "mPositiveFlag", MtProperty::TYPE_U32, &sFsmManager::getFlag<Positive>,
                                  &sFsmManager::setFlag<Positive>, 0, &sFsmManager::getFlagNum<Positive>,
                                  &sFsmManager::FUN_004a7878));
    list->FUN_002234b8(MtProperty(this, "mEventFlag", MtProperty::TYPE_U32, &sFsmManager::getFlag<Event>,
                                  &sFsmManager::setFlag<Event>, 0, &sFsmManager::getFlagNum<Event>,
                                  &sFsmManager::FUN_004a7878));
    list->FUN_002234b8(MtProperty(this, "", MtProperty::TYPE_GROUP_END));
}
#endif

} // namespace mercs
