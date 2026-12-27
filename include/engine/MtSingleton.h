#ifndef ENGINE_MT_SINGLETON_H
#define ENGINE_MT_SINGLETON_H

// A class with one instance. The pointer to it is volatile: the code reads it again before each use, unless the
// source keeps it in a local. The names are ours.
#define MT_SINGLETON(T)            \
  public:                          \
    static T* volatile mpInstance; \
    static T* getInstance() {      \
        return mpInstance;         \
    }

#endif
