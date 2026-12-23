#include "../decomp.h"

/* scans a list of 16-byte entries and returns the stored object whose tag word matches both keys, or 0 */
GAME_FN(0x487930, THISCALL, uint32_t, FindTaggedMatch_487930, (void *self, uint32_t key, int32_t a, int32_t b)) {
    uint32_t esi = FIELD(uint32_t, self, 0x8);
    uint32_t end = FIELD(uint32_t, self, 0xc);
    if (esi == end) {
        return 0;
    }
    for (;;) {
        uint32_t obj = FIELD(uint32_t, (void *)esi, 0x4);
        uint32_t vtbl = *(uint32_t *)(void *)obj;
        uint32_t fn = *(uint32_t *)(void *)(vtbl + 0x10);
        uint32_t p = CALL_THIS(fn, obj);
        uint32_t w = (uint32_t)*(uint16_t *)(void *)p;

        if (key == (w & 1)) {
            uint32_t tag = ((w >> 6) & 0xff) + ((w >> 1) & 0x1f);
            if ((uint32_t)b + (uint32_t)a == tag) {
                return obj;
            }
        }

        esi += 0x10;
        if (esi == FIELD(uint32_t, self, 0xc)) {
            break;
        }
    }
    return 0;
}
