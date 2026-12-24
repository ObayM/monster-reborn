#include "../decomp.h"

typedef struct Obj4a4d60 {
    uint32_t f00; /* 0x00 */
    uint32_t f04; /* 0x04 */
    uint32_t f08; /* 0x08 */
    uint32_t f0c; /* 0x0c */
    uint32_t f10; /* 0x10 */
    uint32_t f14; /* 0x14 */
    uint32_t f18; /* 0x18 */
} Obj4a4d60;
_Static_assert(offsetof(Obj4a4d60, f04) == 4 &&
               offsetof(Obj4a4d60, f08) == 8 &&
               offsetof(Obj4a4d60, f18) == 0x18, "Obj4a4d60");

/* obtains data through a helper stream and returns a status code */
GAME_FN(0x4a4d60, THISCALL, uint32_t, sub_4a4d60_4a4d60,
        (Obj4a4d60 *self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t bl;
    uint32_t esi;
    uint32_t r;
    uint32_t a4val;
    uint32_t g;
    uint32_t gvt;

    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;

    CALL_THIS(0x540e20, (uint32_t)(frame + 0x20));
    CALL_THIS(0x543170, (uint32_t)(frame + 0x20), (uint32_t)(frame + 0x60));

    g = GAME_VAR(uint32_t, 0x5f6e00);
    gvt = *(uint32_t *)g;
    esi = CALL_THIS(*(uint32_t *)gvt, g);

    bl = (esi != 0) ? 1 : 0;
    *(uint8_t *)(frame + 0x18) = bl;
    *(uint32_t *)(frame + 0x1c) = esi;

    r = CALL_THIS(((uint32_t *)*(uint32_t *)esi)[0], esi,
                  (uint32_t)(frame + 0x20));
    if (r != 0) {
        if (bl && esi != 0) {
            CALL_THIS(*(uint32_t *)(*(uint32_t *)esi + 0x18), esi, 1);
        }
        CALL_THIS(0x540e80, (uint32_t)(frame + 0x20));
        CALL_THIS(0x402850, (uint32_t)(frame + 0x60), 1);
        return 1;
    }

    r = CALL_THIS(*(uint32_t *)(*(uint32_t *)esi + 4), esi,
                  (uint32_t)(frame + 0x14), (uint32_t)(frame + 0x10));
    if (r != 0) {
        if (bl && esi != 0) {
            CALL_THIS(*(uint32_t *)(*(uint32_t *)esi + 0x18), esi, 1);
        }
        CALL_THIS(0x540e80, (uint32_t)(frame + 0x20));
        CALL_THIS(0x402850, (uint32_t)(frame + 0x60), 1);
        return 2;
    }

    a4val = *(uint32_t *)(frame + 0x70);
    r = CALL_THIS(0x4a4c50, (uint32_t)self,
                  *(uint32_t *)(frame + 0x14),
                  *(uint32_t *)(frame + 0x10),
                  a4val);
    if (r != 0) {
        if (bl && esi != 0) {
            CALL_THIS(*(uint32_t *)(*(uint32_t *)esi + 0x18), esi, 1);
        }
        CALL_THIS(0x540e80, (uint32_t)(frame + 0x20));
        CALL_THIS(0x402850, (uint32_t)(frame + 0x60), 1);
        return 3;
    }

    if (a4val == 0x20) {
        r = CALL_THIS(*(uint32_t *)(*(uint32_t *)esi + 0xc), esi,
                      self->f04, self->f08 << 2);
        if (r == 0) {
            if (bl && esi != 0) {
                CALL_THIS(*(uint32_t *)(*(uint32_t *)esi + 0x18), esi, 1);
            }
            CALL_THIS(0x540e80, (uint32_t)(frame + 0x20));
            CALL_THIS(0x402850, (uint32_t)(frame + 0x60), 1);
            return 0;
        }
    }

    {
        uint32_t f18 = self->f18;
        r = CALL_THIS(*(uint32_t *)(*(uint32_t *)esi + 8), esi, f18);
    }
    if (bl && esi != 0) {
        CALL_THIS(*(uint32_t *)(*(uint32_t *)esi + 0x18), esi, 1);
    }
    CALL_THIS(0x540e80, (uint32_t)(frame + 0x20));

    {
        uint32_t ptr = *(uint32_t *)(frame + 0x64);
        if (ptr != 0) {
            uint8_t *rc = (uint8_t *)(ptr - 1);
            uint8_t al = *rc;
            if (al == 0 || al == 0xff) {
                CALL_CDECL(0x54a2d0, ptr - 1);
            } else {
                *rc = (uint8_t)(al - 1);
            }
        }
    }
    return (r != 0) ? 4 : 0;
}
