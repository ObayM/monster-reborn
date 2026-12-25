#include "../decomp.h"

/* looks up an object via FindTaggedMatch_487930 and invokes its virtual method at vtable+0x14 */
GAME_FN(0x487df0, THISCALL, uint32_t, sub_487df0, (uint32_t self, uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t obj = CALL(FindTaggedMatch_487930, self, a, b, c);
    if (obj != 0) {
        return CALL_THIS(*(uint32_t *)(*(uint32_t *)obj + 0x14), obj);
    }
    return 0;
}
