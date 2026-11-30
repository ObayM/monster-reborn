#include "../decomp.h"

/* tree container erase(first, last): clears the whole tree when the range is everything, otherwise erases one by one */
GAME_FN(0x55f140, THISCALL, uint32_t *, Tree_EraseRange_55f140, (uint32_t *self, uint32_t *out, uint32_t *first, uint32_t *last)) {
    if (self[3] != 0 && first == (uint32_t *)*(uint32_t *)self[1] && last == (uint32_t *)self[1]) {
        uint32_t tmp[2];
        uint32_t *node;
        CALL_THIS(0x5c1e2d, tmp);
        node = (uint32_t *)((uint32_t *)self[1])[1];
        CALL_THIS(0x5c1e2d, &last);
        if (node != GAME_VAR(uint32_t *, 0xa53708)) {
            uint32_t *n = node;
            do {
                uint32_t *next;
                CALL_THIS(0x55f790, self, n[2]);
                next = (uint32_t *)n[0];
                CALL_CDECL(0x54a2d0, n);
                n = next;
            } while (n != GAME_VAR(uint32_t *, 0xa53708));
        }
        CALL_THIS(0x5c1ec9, &last);
        ((uint32_t *)self[1])[1] = GAME_VAR(uint32_t, 0xa53708);
        self[3] = 0;
        *(uint32_t *)self[1] = self[1];
        ((uint32_t *)self[1])[2] = self[1];
        *out = *(uint32_t *)self[1];
        CALL_THIS(0x5c1ec9, tmp);
        return out;
    }
    while (first != last) {
        uint32_t *old = first;
        uint32_t tmp;
        CALL_THIS(0x55fb20, &first);
        CALL_THIS(0x55f270, self, &tmp, old);
    }
    *out = (uint32_t)first;
    return out;
}
