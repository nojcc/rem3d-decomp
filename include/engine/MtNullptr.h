#ifndef ENGINE_MT_NULLPTR_H
#define ENGINE_MT_NULLPTR_H

// The game's asserts name nullptr, which its compiler does not have, so the game probably had one of its own, like
// this. The name of the type is ours. The compiler does not share a zero that comes from it with a plain 0.
const class MtNullptr {
  public:
    template <class T> operator T*() const {
        return 0;
    }
} nullptr = {};

#endif
