#include "../decomp.h"

/* returns 1 if any object in the 0x10-byte-stride array [begin=+8, end=+0xc] answers true to its vtable[1] query */
GAME_FN(0x40a0a0, THISCALL, uint32_t, Container_AnyVirtualTrue_40a0a0, (uint8_t *self)) {
    uint8_t *p = FIELD(uint8_t *, self, 8);
    uint32_t end = FIELD(uint32_t, self, 0xc);
    if ((uint32_t)p != end) {
        do {
            void *obj = FIELD(void *, p, 4);
            uint32_t r = CALL_THIS(((uint32_t *)FIELD(uint32_t, obj, 0))[1], obj);
            if ((r & 0xff) != 0) {
                return (r & ~0xffu) | 1;
            }
            end = FIELD(uint32_t, self, 0xc);
            p += 0x10;
        } while ((uint32_t)p != end);
    }
    return end & ~0xffu;
}
