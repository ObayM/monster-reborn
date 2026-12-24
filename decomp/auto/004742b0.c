#include "../decomp.h"

/* per-frame update: refreshes timestamps, runs the "state 2" slot update pass, and invokes subsystem hooks */
GAME_FN(0x4742b0, THISCALL, uint32_t, sub_4742b0, (uint8_t *self))
{
    uint32_t outA = 0, outB = 0;

    CALL_THIS(0x4618f0, self, &outA, &outB);
    FIELD(uint32_t, self, 0xa4) = outB;
    FIELD(uint32_t, self, 0xa0) = outA;

    if (FIELD(uint32_t, self, 0xc4) == 2) {
        uint32_t cond;

        if ((CALL_THIS(0x5664a0, (uint8_t *)(uintptr_t)(GAME_VAR(uint32_t, 0x5f2fb8) + 0x410), 0x14) & 0xff) != 0) {
            cond = 1;
        } else {
            uint32_t obj = FIELD(uint32_t, self, 0x9c);
            uint32_t vt = *(uint32_t *)(uintptr_t)obj;
            cond = CALL_THIS(*(uint32_t *)(uintptr_t)(vt + 0x28), (void *)(uintptr_t)obj) & 0xff;
        }

        if (cond != 0) {
            if (FIELD(uint8_t, self, 0xc8) == 0) {
                uint32_t vt0 = *(uint32_t *)self;
                uint32_t r4 = CALL_THIS(*(uint32_t *)(uintptr_t)(vt0 + 4), self);
                if ((r4 & 0xff) == 0) {
                    FIELD(uint32_t, self, 0xc0) = 0;
                    FIELD(uint32_t, self, 0xc4) = 5;
                    CALL_THIS(0x47fcb0, GAME_VAR(uint32_t, 0x5f33e4),
                              FIELD(uint32_t, self, 0xb0), FIELD(uint32_t, self, 0xb4));
                }
            }
            CALL_CDECL(0x5c03d0, 0x10000002u, 0);
        }

        {
            uint32_t idx = FIELD(uint32_t, self, 0xbc) + FIELD(uint32_t, self, 0x1bc) * 4u;
            int32_t count = *(int32_t *)(uintptr_t)(0x5ebf8cu + idx * 4u);
            if (count > 0) {
                uint8_t *p = self + 0xf0;
                int32_t i = 0;
                do {
                    uint32_t vt = *(uint32_t *)p;
                    uint32_t holder = *(uint32_t *)(p + 0x18);
                    int32_t t = *(int32_t *)(uintptr_t)(holder + 4u);
                    int32_t q = t / 1000;
                    int32_t r = t % 1000;
                    uint32_t arg1 = (uint32_t)q + FIELD(uint32_t, self, 0xa0);
                    uint32_t arg2 = (uint32_t)r + FIELD(uint32_t, self, 0xa4);
                    CALL_THIS(*(uint32_t *)(uintptr_t)(vt + 0x10), p, arg1, arg2);
                    vt = *(uint32_t *)p;
                    CALL_THIS(*(uint32_t *)(uintptr_t)(vt + 0x8), p);
                    p += 0xc8;
                    i++;
                    idx = FIELD(uint32_t, self, 0xbc) + FIELD(uint32_t, self, 0x1bc) * 4u;
                    count = *(int32_t *)(uintptr_t)(0x5ebf8cu + idx * 4u);
                } while (i < count);
            }
        }

        {
            uint32_t edi = FIELD(uint32_t, self, 0xbc);
            uint32_t edx = FIELD(uint32_t, self, 0x1bc);
            uint32_t idx = edi + edx * 4u;
            int32_t count = *(int32_t *)(uintptr_t)(0x5ebf8cu + idx * 4u);
            if (count > 0) {
                int32_t i = 0;
                uint8_t *p = self + 0x1b4;
                for (;;) {
                    if (*p != 0) {
                        FIELD(uint32_t, self, 0x1b8 + edi * 4u) = (uint32_t)i;
                        FIELD(uint32_t, self, 0xc0) = 0;
                        FIELD(uint32_t, self, 0xc4) = 3;
                        CALL_THIS(0x47fcb0, GAME_VAR(uint32_t, 0x5f33e4),
                                  FIELD(uint32_t, self, 0xb0), FIELD(uint32_t, self, 0xb4));
                        CALL_CDECL(0x5c03d0, 0x10000001u, 0);
                        break;
                    }
                    i++;
                    p += 0xc8;
                    if (!(i < count)) break;
                }
            }
        }
    }

    if ((CALL_THIS(0x5664a0, (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f33bc), 4) & 0xff) != 0)
        CALL_THIS(0x461610, self);
    if ((CALL_THIS(0x5664a0, (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f33bc), 3) & 0xff) != 0)
        CALL_THIS(0x461780, self);
    return CALL_THIS(0x461ab0, self);
}
