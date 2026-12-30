#include "engine/MtDtiSelecter.h"

void MtDtiSelecter::FUN_001fb874(MtDTI* dti) {
    if (mpDti != dti) {
        mpDti = dti;
    }
}

MtDtiSelecter::MtDtiSelecter() : mpDti(0) {
}

MtDtiSelecter::~MtDtiSelecter() {
}
