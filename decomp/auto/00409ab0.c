#include "../decomp.h"

/* dispatches on the low 7 bits of a global state word: creates or scans shared refs */
typedef struct RefNode16 RefNode16;
struct RefNode16 {
    uint32_t vtbl; /* 0x00 */
    uint32_t obj;  /* 0x04 */
    uint32_t next; /* 0x08 */
    uint32_t prev; /* 0x0c */
};
_Static_assert(offsetof(RefNode16, vtbl) == 0 && offsetof(RefNode16, obj) == 4 &&
               offsetof(RefNode16, next) == 8 && offsetof(RefNode16, prev) == 0xc, "RefNode16");

GAME_FN(0x409ab0, CDECLCALL, uint32_t, sub_409ab0, (void)) {
    uint32_t bit = (GAME_VAR(uint32_t, Event_Current) & 0xffffu) >> 15;
    uint32_t st = GAME_VAR(uint32_t, Command_State);
    uint32_t sel = st & 0x7fu;

    if (sel == 0) {
        uint32_t alloc = CALL(new_54a1d0, 0x10);
        uint32_t obj;
        if (alloc != 0) {
            obj = CALL(sub_458d00, (void *)(uintptr_t)alloc);
        } else {
            obj = 0;
        }
        uint32_t base = GAME_VAR(uint32_t, 0x5f3280);
        uint8_t *vec = (uint8_t *)(uintptr_t)(base + 0x1328);
        RefNode16 ref;
        CALL(ListNode_Init_40c3b0, &ref, 0, 0);
        uint32_t vt = ref.vtbl;
        uint32_t fn = *(uint32_t *)(uintptr_t)(vt + 4);
        CALL_THIS(fn, &ref);
        if (obj != 0) {
            ref.obj = obj;
            ref.prev = (uint32_t)(uintptr_t)&ref;
            ref.next = (uint32_t)(uintptr_t)&ref;
        }
        uint32_t end = *(uint32_t *)(vec + 8);
        CALL(Vec16_Insert_40c3e0, vec, end, (uint32_t)(uintptr_t)&ref);
        CALL(SharedRef_Dtor_40c240, &ref);
        uint32_t s2 = GAME_VAR(uint32_t, Command_State);
        uint32_t ns = s2 ^ (((s2 + 1) ^ s2) & 0x7fu);
        GAME_VAR(uint32_t, Command_State) = ns;
        return ns;
    }

    if (sel != 1) {
        uint32_t base = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t *endp = (uint32_t *)(uintptr_t)(base + 0x1330);
        uint32_t p = *(uint32_t *)(uintptr_t)(base + 0x132c);
        if (p != *endp) {
            do {
                uint32_t obj = *(uint32_t *)(uintptr_t)(p + 4);
                uint32_t vt = *(uint32_t *)(uintptr_t)obj;
                uint32_t fn = *(uint32_t *)(uintptr_t)(vt + 4);
                uint32_t r = CALL_THIS(fn, (void *)(uintptr_t)obj);
                if ((r & 0xffu) != 0) {
                    return r;
                }
                p += 0x10;
            } while (p != *endp);
        }
        uint32_t s2 = GAME_VAR(uint32_t, Command_State);
        uint32_t ns = s2 & ~0x4000u;
        GAME_VAR(uint32_t, Command_State) = ns;
        return ns;
    }

    {
        uint32_t g = ORIG_STACK(uint32_t, 0x8);
        uint16_t gw = (uint16_t)(g & 0xffffu);
        uint16_t word1 = (uint16_t)((gw & 0xffcbu) | 0x000au);
        word1 = (uint16_t)((word1 & 0xfffeu) | (bit & 1u));

        uint32_t base_tbl = SpellPlace_Card + 0xd44u * bit;
        for (uint32_t i = 0; i < 5; i++) {
            uint32_t entry_addr = 0x5da410u + i * 4u;
            uint32_t matched = 0;
            uint32_t j;
            for (j = 0; j < 5; j++) {
                uint32_t idval = *(uint16_t *)(uintptr_t)entry_addr;
                uint32_t cr = CALL(Card_FromKind, idval);
                uint32_t ev = *(uint32_t *)(uintptr_t)(base_tbl + j * 0x90u);
                if ((uint16_t)cr == (uint16_t)(ev & 0xfffu)) {
                    matched = 1;
                    break;
                }
            }
            if (matched) {
                uint16_t word2 = (uint16_t)(((j & 0xffu) << 6) | (word1 & 0xc03fu));
                uint32_t slot = (g & 0xffff0000u) | (uint32_t)word2;
                uint32_t alloc = CALL(new_54a1d0, 0x130);
                uint32_t obj;
                if (alloc != 0) {
                    obj = CALL(Effect_Init, (void *)(uintptr_t)alloc, i,
                                    (uint32_t)(uintptr_t)&slot, 1);
                } else {
                    obj = 0;
                }
                uint32_t base = GAME_VAR(uint32_t, 0x5f3280);
                uint8_t *vec = (uint8_t *)(uintptr_t)(base + 0x1328);
                RefNode16 ref;
                ref.vtbl = 0x5da438u;
                ref.obj = 0;
                ref.next = 0;
                ref.prev = 0;
                uint32_t fn = GAME_VAR(uint32_t, 0x5da43c);
                CALL_THIS(fn, &ref);
                if (obj != 0) {
                    ref.obj = obj;
                    ref.prev = (uint32_t)(uintptr_t)&ref;
                    ref.next = (uint32_t)(uintptr_t)&ref;
                }
                uint32_t end = *(uint32_t *)(vec + 8);
                CALL(Vec16_Insert_40c3e0, vec, end, (uint32_t)(uintptr_t)&ref);
                CALL(SharedRef_Dtor_40c240, &ref);
            }
        }
        uint32_t s2 = GAME_VAR(uint32_t, Command_State);
        uint32_t ns = s2 ^ (((s2 + 1) ^ s2) & 0x7fu);
        GAME_VAR(uint32_t, Command_State) = ns;
        return ns;
    }
}
