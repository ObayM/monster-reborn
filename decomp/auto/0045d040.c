#include "../decomp.h"

/* gather active entries whose flags match mask, sort them, then invoke each one's virtual method at slot 2 */
GAME_FN(0x45d040, CDECLCALL, void, Objects_DispatchByMask, (uint32_t mask)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *iter_slot = (uint32_t *)(frame + 0x8);
    uint32_t *val_slot = (uint32_t *)(frame + 0xc);

    uint32_t begin = GAME_VAR(uint32_t, 0x5f3304);
    uint32_t end = GAME_VAR(uint32_t, 0x5f3308);
    uint32_t cap = GAME_VAR(uint32_t, 0x5f3324);
    uint32_t size = begin ? ((uint32_t)((int32_t)(end - begin) >> 2)) : 0;

    if (size < cap) {
        *val_slot = 0;
        size = begin ? ((uint32_t)((int32_t)(end - begin) >> 2)) : 0;
        if (size < cap) {
            uint32_t cur = CALL(Vector_Size, 0x5f3300);
            CALL(Vector_InsertN_43c2d0, 0x5f3300, end, cap - cur, val_slot);
        } else {
            uint32_t cur = CALL(Vector_Size, 0x5f3300);
            if (cap < cur) {
                uint32_t b = GAME_VAR(uint32_t, 0x5f3304);
                uint32_t e = GAME_VAR(uint32_t, 0x5f3308);
                CALL(Vec_CopyDownSetEnd, 0x5f3300, b + cap * 4, e);
            }
        }
        begin = GAME_VAR(uint32_t, 0x5f3304);
    }

    uint32_t start = begin;
    uint32_t *out = (uint32_t *)start;
    int32_t count = 0;
    uint32_t sentinel = GAME_VAR(uint32_t, 0x5f331c);

    *iter_slot = *(uint32_t *)sentinel;
    if (*iter_slot != sentinel) {
        do {
            uint32_t node = ((uint32_t *)*iter_slot)[3];
            if (*(uint8_t *)(node + 4) != 0 && (*(uint32_t *)(node + 8) & mask) != 0) {
                *out = node;
                count++;
                out++;
            }
            CALL(MapIter_Inc_45e000, iter_slot);
        } while (*iter_slot != GAME_VAR(uint32_t, 0x5f331c));
    }

    CALL(Qsort_5c3ee9, start, (uint32_t)count, 4, 0x45d150);

    if (count > 0) {
        uint32_t *p = (uint32_t *)start;
        int32_t n = count;
        do {
            uint32_t obj = *p;
            uint32_t *vtbl = *(uint32_t **)obj;
            CALL_THIS(vtbl[2], obj);
            p++;
            n--;
        } while (n != 0);
    }
}
