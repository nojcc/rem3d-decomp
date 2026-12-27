// Small functions whose classes are not identified yet. Class names are placeholders made from an address.

struct Unk0020cedc {
    char unk0[0xF0];
    float unkF0;

    float FUN_0020cedc() const;
};

float Unk0020cedc::FUN_0020cedc() const {
    return unkF0;
}

struct Unk0012f75c {
    char unk0[0x4C];
    unsigned int mFlags;

    void FUN_0012f75c(bool enabled);
};

void Unk0012f75c::FUN_0012f75c(bool enabled) {
    if (enabled) {
        mFlags |= 1;
    } else {
        mFlags &= ~1;
    }
}

extern int DAT_008ab860;

int FUN_006fadd4() {
    return DAT_008ab860;
}

int FUN_00478c4c(const char* name);

struct Unk0023f57c {
    int unk0;
    int unk4;

    void FUN_0023f57c(const char* name);
};

void Unk0023f57c::FUN_0023f57c(const char* name) {
    unk4 = FUN_00478c4c(name);
}
