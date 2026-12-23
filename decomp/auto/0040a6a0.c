#include "../decomp.h"

typedef struct SharedRefLocal SharedRefLocal;
struct SharedRefLocal {
    uint32_t vtbl; /* 0x00 */
    uint32_t obj;  /* 0x04 */
    uint32_t next; /* 0x08 */
    uint32_t prev; /* 0x0c */
};
_Static_assert(offsetof(SharedRefLocal, vtbl) == 0 && offsetof(SharedRefLocal, obj) == 4 &&
               offsetof(SharedRefLocal, next) == 8 && offsetof(SharedRefLocal, prev) == 0xc,
               "SharedRefLocal");

/* checks a flag, may insert a shared object reference, then scans the list for a true predicate */
GAME_FN(0x40a6a0, CDECLCALL, uint32_t, sub_40a6a0, (void)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t flags = GAME_VAR(uint32_t, 0xa558ac);
    uint32_t esi_val = (uint32_t)GAME_VAR(uint16_t, 0xa550a2);

    if ((flags & 0x7fu) == 0) {
        uint32_t b = (uint32_t)GAME_VAR(uint8_t, 0xa550a4);
        uint32_t diff = ((flags + 1u) ^ flags) & 0x7fu;
        flags = flags ^ diff;
        GAME_VAR(uint32_t, 0xa558ac) = flags;

        uint16_t w = (uint16_t)((((0xc000u | (b & 0x1fu)) << 1)) |
                                ((uint32_t)GAME_VAR(uint16_t, 0xa550a0) >> 15));
        *(volatile uint16_t *)(frame + 0x8) = w;

        uint32_t w_addr = (uint32_t)(frame + 0x8);
        uint32_t alloc = CALL_CDECL(0x54a1d0, 0xacu);
        uint32_t res;
        if (alloc != 0) {
            res = CALL_THIS(0x4568c0, alloc, w_addr, esi_val);
        } else {
            res = 0;
        }

        uint32_t gp = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t ref_addr = (uint32_t)(frame + 0x0c);
        volatile SharedRefLocal *ref = (volatile SharedRefLocal *)(frame + 0x0c);

        ref->obj = 0;
        ref->vtbl = 0x5da438u;
        ref->prev = 0;
        ref->next = 0;

        CALL_THIS(GAME_VAR(uint32_t, 0x5da43c), ref_addr);

        if (res != 0) {
            ref->obj = res;
            ref->prev = ref_addr;
            ref->next = ref_addr;
        }

        uint32_t pos = *(uint32_t *)(gp + 0x1330u);
        CALL_THIS(0x40c3e0, gp + 0x1328u, pos, ref_addr);

        ref->vtbl = 0x5da438u;
        CALL_THIS(0x443050, ref_addr);
    }

    uint32_t gp2 = GAME_VAR(uint32_t, 0x5f3280);
    uint32_t it = *(uint32_t *)(gp2 + 0x132cu);
    uint32_t end = *(uint32_t *)(gp2 + 0x1330u);
    if (it != end) {
        do {
            uint32_t obj = *(uint32_t *)(it + 4u);
            uint32_t vtbl = *(uint32_t *)obj;
            uint32_t fn = *(uint32_t *)(vtbl + 4u);
            uint32_t r = CALL_THIS(fn, obj);
            if ((r & 0xffu) != 0) {
                return r;
            }
            end = *(uint32_t *)(gp2 + 0x1330u);
            it += 0x10u;
        } while (it != end);
    }

    uint32_t f2 = GAME_VAR(uint32_t, 0xa558ac);
    f2 &= 0xffffbfffu;
    GAME_VAR(uint32_t, 0xa558ac) = f2;
    return f2;
}
