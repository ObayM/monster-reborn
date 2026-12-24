#include "../decomp.h"

/* resize a vector of 8-byte owned entries at self+0x60 to the count at self+4 */
GAME_FN(0x560000, THISCALL, void, Vec_Resize_560000, (uint32_t *self)) {
    uint8_t *tmp = (uint8_t *)guest_frame() + 0x0c;
    uint32_t begin = FIELD(uint32_t, self, 0x60);
    uint32_t n = FIELD(uint32_t, self, 4);
    uint32_t size;

    tmp[0] = 0;
    FIELD(uint32_t, tmp, 4) = 0;

    if (begin == 0) {
        size = 0;
    } else {
        size = (uint32_t)(((int32_t)(FIELD(uint32_t, self, 0x64) - begin)) >> 3);
    }

    if (size < n) {
        CALL_THIS(0x55d580, (uint32_t)self + 0x5c, FIELD(uint32_t, self, 0x64), n - size, tmp);
    } else if (begin != 0) {
        uint32_t end = FIELD(uint32_t, self, 0x64);
        size = (uint32_t)(((int32_t)(end - begin)) >> 3);
        if (n < size) {
            uint32_t newend = begin + n * 8;
            uint32_t p;
            for (p = newend; p != end; p += 8) {
                if (FIELD(uint8_t, (void *)p, 0) != 0) {
                    uint32_t obj = FIELD(uint32_t, (void *)p, 4);
                    if (obj != 0) {
                        uint32_t vtbl = FIELD(uint32_t, (void *)obj, 0);
                        CALL_THIS(FIELD(uint32_t, (void *)vtbl, 0), (void *)obj, 1);
                    }
                }
            }
            FIELD(uint32_t, self, 0x64) = newend;
        }
    }

    if (tmp[0] != 0) {
        uint32_t obj = FIELD(uint32_t, tmp, 4);
        if (obj != 0) {
            uint32_t vtbl = FIELD(uint32_t, (void *)obj, 0);
            CALL_THIS(FIELD(uint32_t, (void *)vtbl, 0), (void *)obj, 1);
        }
    }
}
