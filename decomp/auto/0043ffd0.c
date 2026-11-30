#include "../decomp.h"

/* destroys every 16-byte element in a vector (calling vtable[0](0) on each), frees the buffer and clears begin/end/cap */
GAME_FN(0x43ffd0, THISCALL, void, Vector_DestroyAll_43ffd0, (uint32_t *self)) {
    uint32_t *end = (uint32_t *)self[2];
    uint32_t *p = (uint32_t *)self[1];
    if (p != end) {
        do {
            CALL_THIS(((uint32_t *)*p)[0], p, 0);
            p += 4;
        } while (p != end);
    }
    CALL_CDECL(0x54a2d0, self[1]);
    self[1] = 0;
    self[2] = 0;
    self[3] = 0;
}
