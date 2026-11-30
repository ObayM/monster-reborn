#include "../decomp.h"

/* gather active entries whose flags match the mask, sort them, then call each one's virtual method at slot 2 */
GAME_FN(0x45d040, CDECLCALL, void, Objects_DispatchByMask_45d040, (uint32_t mask)) {
    uint32_t zero;
    uint32_t iter;
    uint32_t *out;
    uint32_t *start;
    int32_t count;
    uint32_t begin = GAME_VAR(uint32_t, 0x5f3304);
    uint32_t end = GAME_VAR(uint32_t, 0x5f3308);
    uint32_t cap = GAME_VAR(uint32_t, 0x5f3324);
    uint32_t size;

    size = begin ? ((uint32_t)((int32_t)(end - begin) >> 2)) : 0;
    if (size < cap) {
        zero = 0;
        size = begin ? ((uint32_t)((int32_t)(end - begin) >> 2)) : 0;
        if (size < cap) {
            uint32_t cur = CALL_THIS(0x44ee10, 0x5f3300);
            CALL_THIS(0x43c2d0, 0x5f3300, end, cap - cur, &zero);
        } else {
            uint32_t cur = CALL_THIS(0x44ee10, 0x5f3300);
            if (cap < cur) {
                uint32_t b = GAME_VAR(uint32_t, 0x5f3304);
                uint32_t e = GAME_VAR(uint32_t, 0x5f3308);
                CALL_THIS(0x43c4e0, 0x5f3300, b + cap * 4, e);
            }
        }
        begin = GAME_VAR(uint32_t, 0x5f3304);
    }

    start = (uint32_t *)begin;
    out = start;
    count = 0;
    iter = *(uint32_t *)GAME_VAR(uint32_t, 0x5f331c);
    if (iter != GAME_VAR(uint32_t, 0x5f331c)) {
        do {
            uint32_t node = ((uint32_t *)iter)[3];
            if (*(uint8_t *)(node + 4) != 0 && (*(uint32_t *)(node + 8) & mask) != 0) {
                *out = node;
                count++;
                out++;
            }
            CALL_THIS(0x45e000, &iter);
        } while (iter != GAME_VAR(uint32_t, 0x5f331c));
    }

    CALL_CDECL(0x5c3ee9, start, count, 4, 0x45d150);

    if (count > 0) {
        do {
            uint32_t obj = *start;
            uint32_t *vtbl = *(uint32_t **)obj;
            CALL_THIS(vtbl[2], obj);
            start++;
            count--;
        } while (count != 0);
    }
}
