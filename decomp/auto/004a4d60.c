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

/* Retrieves data through a stream helper and returns a status code. */
GAME_FN(0x4a4d60, THISCALL, uint32_t, sub_4a4d60_4a4d60,
        (Obj4a4d60 *self, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5)) {
    uint32_t local[12];
    uint32_t out1 = ORIG_STACK(uint32_t, 0x14);
    uint32_t out2 = ORIG_STACK(uint32_t, 0x10);
    uint32_t esi;
    uint8_t flag;
    uint32_t globalObj;
    uint32_t globalVt;

    (void)p3;
    (void)p4;

    CALL_THIS(0x540e20, (uint32_t)local);
    CALL_THIS(0x543170, (uint32_t)local, (uint32_t)&p1);

    globalObj = GAME_VAR(uint32_t, 0x5f6e00);
    globalVt = *(uint32_t *)globalObj;
    esi = CALL_THIS(*(uint32_t *)globalVt, globalObj);
    flag = (esi != 0) ? 1 : 0;

    {
        uint32_t vt = *(uint32_t *)esi;
        uint32_t r = CALL_THIS(*(uint32_t *)vt, esi, (uint32_t)local);
        if (r != 0) {
            if (flag && esi != 0) {
                uint32_t v = *(uint32_t *)esi;
                CALL_THIS(*(uint32_t *)(v + 0x18), esi, 1);
            }
            CALL_THIS(0x540e80, (uint32_t)local);
            CALL_THIS(0x402850, (uint32_t)&p1, 1);
            return 1;
        }
    }

    {
        uint32_t vt = *(uint32_t *)esi;
        uint32_t r = CALL_THIS(*(uint32_t *)(vt + 4), esi,
                               (uint32_t)&out1, (uint32_t)&out2);
        if (r != 0) {
            if (flag && esi != 0) {
                uint32_t v = *(uint32_t *)esi;
                CALL_THIS(*(uint32_t *)(v + 0x18), esi, 1);
            }
            CALL_THIS(0x540e80, (uint32_t)local);
            CALL_THIS(0x402850, (uint32_t)&p1, 1);
            return 2;
        }
    }

    if (CALL_THIS(0x4a4c50, (uint32_t)self, out1, out2, p5) != 0) {
        if (flag && esi != 0) {
            uint32_t v = *(uint32_t *)esi;
            CALL_THIS(*(uint32_t *)(v + 0x18), esi, 1);
        }
        CALL_THIS(0x540e80, (uint32_t)local);
        CALL_THIS(0x402850, (uint32_t)&p1, 1);
        return 3;
    }

    if (p5 == 0x20) {
        uint32_t vt = *(uint32_t *)esi;
        uint32_t r = CALL_THIS(*(uint32_t *)(vt + 0xc), esi,
                               self->f04, self->f08 << 2);
        if (r == 0) {
            if (flag && esi != 0) {
                uint32_t v = *(uint32_t *)esi;
                CALL_THIS(*(uint32_t *)(v + 0x18), esi, 1);
            }
            CALL_THIS(0x540e80, (uint32_t)local);
            CALL_THIS(0x402850, (uint32_t)&p1, 1);
            return 0;
        }
    }

    {
        uint32_t vt = *(uint32_t *)esi;
        uint32_t r = CALL_THIS(*(uint32_t *)(vt + 8), esi, self->f18);

        if (flag && esi != 0) {
            uint32_t v = *(uint32_t *)esi;
            CALL_THIS(*(uint32_t *)(v + 0x18), esi, 1);
        }
        CALL_THIS(0x540e80, (uint32_t)local);

        if (p2 != 0) {
            uint8_t *rc = (uint8_t *)(p2 - 1);
            uint8_t al = *rc;
            if (al != 0 && al != 0xff) {
                *rc = (uint8_t)(al - 1);
            } else {
                CALL_CDECL(0x54a2d0, (uint32_t)(p2 - 1));
            }
        }

        return (r != 0) ? 4 : 0;
    }
}
