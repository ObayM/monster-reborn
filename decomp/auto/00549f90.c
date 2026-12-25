#include "../decomp.h"

/* releases an owned array (vector deleting with element size 0x10) and clears the pointer */
GAME_FN(0x549f90, THISCALL, void, Array_Release, (uint32_t *self)) {
    uint32_t p = FIELD(uint32_t, self, 4);
    if (p != 0 && FIELD(uint8_t, self, 8) != 0) {
        if (p != 0) {
            uint32_t cnt = FIELD(uint32_t, p, -4);
            CALL(VectorDtorIterator_5c3c2d, p, 0x10, cnt, AT_RefStr_Release);
            CALL(sub_54a2d0, p - 4);
        }
        FIELD(uint8_t, self, 8) = 0;
    }
    FIELD(uint32_t, self, 4) = 0;
}
