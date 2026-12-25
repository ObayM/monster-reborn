#include "../decomp.h"

typedef struct LocalSharedRef_40a230 LocalSharedRef_40a230;
struct LocalSharedRef_40a230 {
    uint32_t vtbl; /* 0x00 */
    uint32_t obj;  /* 0x04 */
    uint32_t next; /* 0x08 */
    uint32_t prev; /* 0x0c */
};
_Static_assert(offsetof(LocalSharedRef_40a230, vtbl) == 0x00 &&
               offsetof(LocalSharedRef_40a230, obj) == 0x04 &&
               offsetof(LocalSharedRef_40a230, next) == 0x08 &&
               offsetof(LocalSharedRef_40a230, prev) == 0x0c,
               "LocalSharedRef_40a230");

/* Advances the state timer and either registers a new shared object or polls existing ones. */
GAME_FN(0x40a230, CDECLCALL, void, sub_40a230, (void)) {
    uint32_t flags = GAME_VAR(uint32_t, Command_State);
    uint32_t w2 = (uint32_t)GAME_VAR(uint16_t, 0xa550a2);
    uint32_t bit = w2 & 1u;
    uint32_t hi = w2 >> 8;

    if ((flags & 0x7fu) == 0u) {
        uint32_t newFlags = flags ^ (((flags + 1u) ^ flags) & 0x7fu);
        GAME_VAR(uint32_t, Command_State) = newFlags;

        uint32_t idx = 0x90u * hi + 0xd44u * bit;
        uint32_t tblDw = *(uint32_t *)(uintptr_t)(Place_Card + idx);
        uint16_t tblW = *(uint16_t *)(uintptr_t)(Place_Flags + idx);
        uint32_t uVar2 = tblDw & 0xfffu;

        uint32_t tmp = ((uint32_t)(tblW & 0xfffeu) << 13) | (hi & 0x1fu);
        uint16_t local18 = (uint16_t)((tmp << 1) | bit);

        uint32_t d4 = GAME_VAR(uint32_t, 0xa550a4);
        uint16_t local14 = (uint16_t)(((d4 >> 7) & 0x3eu) | (d4 & 1u));

        uint32_t pool = CALL(new_54a1d0, 0x20u);
        uint32_t objval = 0;
        if (pool != 0u) {
            objval = CALL(CardList_Init_456490, pool, uVar2,
                               (uint32_t)(uintptr_t)&local14,
                               (uint32_t)(uintptr_t)&local18);
        }

        LocalSharedRef_40a230 ref;
        uint32_t base = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t vecBase = base + 0x1328u;

        ref.obj = 0;
        ref.vtbl = 0x5da438u;
        ref.prev = 0;
        ref.next = 0;
        (void)CALL_THIS(GAME_VAR(uint32_t, 0x5da43c), (uint32_t)(uintptr_t)&ref);

        if (objval != 0u) {
            ref.obj = objval;
            ref.prev = (uint32_t)(uintptr_t)&ref;
            ref.next = (uint32_t)(uintptr_t)&ref;
        }

        uint32_t end = *(uint32_t *)(uintptr_t)(vecBase + 8u);
        (void)CALL(Vec16_Insert_40c3e0, vecBase, end, (uint32_t)(uintptr_t)&ref);
        (void)CALL(SharedRef_Dtor_40c240, (uint32_t)(uintptr_t)&ref);
        return;
    }

    {
        uint32_t base = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t endAddr = base + 0x1330u;
        uint32_t it = *(uint32_t *)(uintptr_t)(base + 0x132cu);
        uint32_t end = *(uint32_t *)(uintptr_t)endAddr;

        while (it != end) {
            uint32_t inner = *(uint32_t *)(uintptr_t)(it + 4u);
            uint32_t vtbl = *(uint32_t *)(uintptr_t)inner;
            uint32_t fn = *(uint32_t *)(uintptr_t)(vtbl + 4u);
            uint32_t r = CALL_THIS(fn, inner);
            if ((r & 0xffu) != 0u) {
                return;
            }
            end = *(uint32_t *)(uintptr_t)endAddr;
            it += 0x10u;
        }

        uint16_t wa4 = GAME_VAR(uint16_t, 0xa550a4);
        uint16_t wa2 = GAME_VAR(uint16_t, 0xa550a2);
        uint16_t wa6 = GAME_VAR(uint16_t, 0xa550a6);
        uint32_t arg3 = (end & 0xffff0000u) | (uint32_t)wa6;

        (void)CALL(sub_56ab60, (uint32_t)wa4, (uint32_t)wa2, arg3);

        uint32_t cur = GAME_VAR(uint32_t, Command_State);
        GAME_VAR(uint32_t, Command_State) = cur & 0xffffbfffu;
    }
}
