#include "../decomp.h"

/* gathers active objects from the global list whose flags match the mask, sorts them, and calls virtual method 3 on each */
GAME_FN(0x45d170, CDECLCALL, void, ObjList_DispatchMasked_45d170, (uint32_t arg, uint32_t mask)) {
    uint32_t local = 0;
    uint32_t iter;
    uint32_t *begin = GAME_VAR(uint32_t *, 0x5f3304);
    uint32_t *end = GAME_VAR(uint32_t *, 0x5f3308);
    uint32_t count = GAME_VAR(uint32_t, 0x5f3324);
    uint32_t size;
    uint32_t *out;
    int32_t n;

    size = begin ? (uint32_t)(((int32_t)end - (int32_t)begin) >> 2) : 0;
    if (size < count) {
        local = 0;
        size = begin ? (uint32_t)(((int32_t)end - (int32_t)begin) >> 2) : 0;
        if (size < count) {
            uint32_t sz = CALL_THIS(0x44ee10, 0x5f3300);
            CALL_THIS(0x43c2d0, 0x5f3300, end, count - sz, &local);
        } else {
            uint32_t sz = CALL_THIS(0x44ee10, 0x5f3300);
            if (count < sz) {
                CALL_THIS(0x43c4e0, 0x5f3300, GAME_VAR(uint32_t *, 0x5f3304) + count, GAME_VAR(uint32_t *, 0x5f3308));
            }
        }
        begin = GAME_VAR(uint32_t *, 0x5f3304);
    }

    out = begin;
    n = 0;
    iter = *GAME_VAR(uint32_t *, 0x5f331c);
    if (iter != GAME_VAR(uint32_t, 0x5f331c)) {
        do {
            uint32_t node = ((uint32_t *)iter)[3];
            if (*(uint8_t *)(node + 4) != 0 && (*(uint32_t *)(node + 8) & mask) != 0) {
                *out = node;
                n++;
                out++;
            }
            CALL_THIS(0x45e000, &iter);
        } while (iter != GAME_VAR(uint32_t, 0x5f331c));
    }

    CALL_CDECL(0x5c3ee9, begin, n, 4, 0x45d150);

    if (n > 0) {
        uint32_t *p = begin;
        do {
            uint32_t obj = *p;
            CALL_THIS(((uint32_t *)*(uint32_t *)obj)[3], obj, arg);
            p++;
            n--;
        } while (n != 0);
    }
}
