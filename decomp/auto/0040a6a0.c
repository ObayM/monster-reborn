#include "../decomp.h"

typedef struct SharedRefLocal SharedRefLocal;
struct SharedRefLocal {
    uint32_t vtbl; /* 0x00 */
    uint32_t obj;  /* 0x04 */
    uint32_t next; /* 0x08 */
    uint32_t prev; /* 0x0c */
};
_Static_assert(offsetof(SharedRefLocal, vtbl) == 0 &&
               offsetof(SharedRefLocal, obj) == 4 &&
               offsetof(SharedRefLocal, next) == 8 &&
               offsetof(SharedRefLocal, prev) == 0xc,
               "SharedRefLocal");

/* checks a flag, may insert an object reference, then scans the object list for a true predicate */
GAME_FN(0x40a6a0, CDECLCALL, uint32_t, sub_40a6a0, (void)) {
    uint32_t flags = GAME_VAR(uint32_t, Command_State);
    uint32_t esi_val = (uint32_t)GAME_VAR(uint16_t, Event_Arg1);

    if ((flags & 0x7fu) == 0) {
        uint32_t b = (uint32_t)GAME_VAR(uint8_t, Event_Arg2);
        uint32_t ecx = ((flags + 1u) ^ flags) & 0x7fu;
        uint32_t newflags = flags ^ ecx;
        GAME_VAR(uint32_t, Command_State) = newflags;

        uint16_t a0 = GAME_VAR(uint16_t, Event_Current);
        uint32_t edx = 0xc000u | (b & 0x1fu);
        edx <<= 1;
        uint16_t w = (uint16_t)(edx | ((uint32_t)a0 >> 15));

        uint8_t *frame = (uint8_t *)guest_frame();
        uint16_t *w_slot = (uint16_t *)(frame + 0x8);
        SharedRefLocal *local = (SharedRefLocal *)(frame + 0xc);
        *w_slot = w;

        uint32_t res_esi;
        uint32_t alloc = CALL(new_54a1d0, 0xacu);
        if (alloc != 0) {
            res_esi = CALL(DiceEffect_Ctor, alloc, w_slot, esi_val);
        } else {
            res_esi = 0;
        }

        uint32_t gp = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t vec = gp + 0x1328u;

        local->obj = 0;
        local->vtbl = 0x5da438u;
        local->prev = 0;
        local->next = 0;

        CALL_THIS(GAME_VAR(uint32_t, 0x5da43c), local);

        if (res_esi != 0) {
            local->obj = res_esi;
            local->prev = (uint32_t)local;
            local->next = (uint32_t)local;
        }

        uint32_t pos = *(uint32_t *)(vec + 8u);
        CALL(Vec16_Insert_40c3e0, vec, pos, local);

        local->vtbl = 0x5da438u;
        CALL(SharedRef_Release, local);
    }

    uint32_t gp2 = GAME_VAR(uint32_t, 0x5f3280);
    uint32_t it = *(uint32_t *)(gp2 + 0x132cu);
    uint32_t end_addr = gp2 + 0x1330u;
    uint32_t end = *(uint32_t *)end_addr;
    if (it != end) {
        do {
            uint32_t obj = *(uint32_t *)(it + 4u);
            uint32_t vtbl = *(uint32_t *)obj;
            uint32_t fn = *(uint32_t *)(vtbl + 4u);
            uint32_t r = CALL_THIS(fn, obj);
            if ((r & 0xffu) != 0) {
                return r;
            }
            end = *(uint32_t *)end_addr;
            it += 0x10u;
        } while (it != end);
    }

    uint32_t f2 = GAME_VAR(uint32_t, Command_State);
    f2 &= 0xffffbfffu;
    GAME_VAR(uint32_t, Command_State) = f2;
    return f2;
}
