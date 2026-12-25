#include "../decomp.h"

/* builds a shared-reference entry for the current slot and advances/clears a two-state flag */
typedef struct Ref408b90 Ref408b90;
struct Ref408b90 {
    uint32_t vtbl;        /* 0x00 */
    uint32_t obj;         /* 0x04 */
    Ref408b90 *next;      /* 0x08 */
    Ref408b90 *prev;      /* 0x0c */
};
_Static_assert(offsetof(Ref408b90, vtbl) == 0 && offsetof(Ref408b90, obj) == 4 &&
               offsetof(Ref408b90, next) == 8 && offsetof(Ref408b90, prev) == 0xc, "Ref408b90");

GAME_FN(0x408b90, CDECLCALL, uint32_t, Ref_Update, (void)) {
    uint32_t esi = (GAME_VAR(uint32_t, Event_Current) & 0xffff) >> 15;
    uint32_t a2 = (uint32_t)GAME_VAR(uint16_t, Event_Arg1);
    uint32_t edi = ((GAME_VAR(uint32_t, Event_Arg2) & 0xffff) << 16) | a2;
    uint32_t state = GAME_VAR(uint32_t, Command_State) & 0x7f;

    if (state == 0) {
        uint32_t e = esi & 1;
        uint32_t idx = e + e * 2;
        idx = idx + idx * 8;
        idx = idx << 1;
        idx = idx - e;
        idx = idx << 4;
        idx = idx + e;
        uint32_t w = (uint32_t)*(uint16_t *)(Player_HandCount + idx * 4);
        uint32_t tag = w & 0xff00;
        if (tag < 0x200) {
            uint32_t v = GAME_VAR(uint32_t, Command_State) & ~0x4000u;
            GAME_VAR(uint32_t, Command_State) = v;
            return v;
        }
        uint32_t p = CALL(new_54a1d0, 0xa4);
        uint32_t ebx;
        if (p == 0) {
            ebx = 0;
        } else {
            ebx = CALL(DuelEffectShuffle_Construct, (void *)p, esi);
        }
        uint32_t base = GAME_VAR(uint32_t, 0x5f3280);
        Ref408b90 local;
        local.obj = 0;
        local.vtbl = 0x5da438;
        local.prev = 0;
        local.next = 0;
        CALL_THIS(GAME_VAR(uint32_t, 0x5da43c), &local);
        if (ebx != 0) {
            local.obj = ebx;
            local.prev = &local;
            local.next = &local;
        }
        uint32_t pos = *(uint32_t *)(base + 0x1330);
        CALL(Vec16_Insert_40c3e0, (void *)(base + 0x1328), pos, (uint32_t)&local);
        local.vtbl = 0x5da438;
        CALL(SharedRef_Release, &local);
        uint32_t r = CALL(Record_GetSubBlock, esi, 0xd);
        CALL(sub_43c720, (void *)r);
        uint32_t v = GAME_VAR(uint32_t, Command_State);
        uint32_t d = v + 1;
        d ^= v;
        d &= 0x7f;
        v ^= d;
        GAME_VAR(uint32_t, Command_State) = v;
        return v;
    }
    if (state == 1) {
        uint32_t base = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t cur = *(uint32_t *)(base + 0x132c);
        uint32_t end = *(uint32_t *)(base + 0x1330);
        if (cur != end) {
            do {
                uint32_t obj = *(uint32_t *)(cur + 4);
                uint32_t vtbl = *(uint32_t *)obj;
                uint32_t r = CALL_THIS(*(uint32_t *)(vtbl + 4), (void *)obj);
                uint32_t al = r & 0xff;
                if (al != 0) {
                    /* the bool-returning callee only writes AL; the vector end pointer in EAX survives in the upper bits */
                    return (end & 0xffffff00u) | al;
                }
                end = *(uint32_t *)(base + 0x1330);
                cur += 0x10;
            } while (cur != end);
        }
        CALL(sub_5c3bf5, edi);
        CALL(Deck_Shuffle, esi, 3);
        CALL(sub_408b20, esi);
        uint32_t v = GAME_VAR(uint32_t, Command_State) & ~0x4000u;
        GAME_VAR(uint32_t, Command_State) = v;
        return v;
    }
    return state - 1;
}
