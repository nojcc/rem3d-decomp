#ifndef ENGINE_UNK00126320_H
#define ENGINE_UNK00126320_H

// Probably a path split into its parts, with the current directory put before a relative one.
class Unk00126320 {
  public:
    Unk00126320(const char* path);
    ~Unk00126320();

    char unk00[261];  // probably the full path
    char unk105[261]; // probably its directory
    char unk20A[32];  // only ever cleared: probably room for a device
    char unk22A[256]; // probably its name, with the extension
    char unk32A[256]; // probably its name without the extension
    char unk42A[256]; // probably its extension
};

#endif
