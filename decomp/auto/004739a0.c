#include "../decomp.h"

/* per-tick update: refresh frame time, advance the state machine, service tracked objects, then run subsystem hooks */
GAME_FN(0x4739a0, THISCALL, uint32_t, Tick_4739a0, (uint8_t *self)) {
    uint32_t outA = 0, outB = 0;
    int32_t state;

    CALL_THIS(0x4618f0, self, (uint32_t)&outA, (uint32_t)&outB);
    FIELD(uint32_t, self, 0xa4) = outB;
    state = (int32_t)FIELD(uint32_t, self, 0xc4);
    FIELD(uint32_t, self, 0xa0) = outA;

    if (state == 2) {
        uint32_t c = (uint8_t)CALL_THIS(0x5664a0, (uint8_t *)(GAME_VAR(uint32_t, 0x5f2fb8) + 0x410), 0x14);
        if (c == 0) {
            uint8_t *p = (uint8_t *)FIELD(uint32_t, self, 0x9c);
            c = (uint8_t)CALL_THIS((*(uint32_t **)p)[10], p);
        }
        if (c != 0) {
            if (FIELD(uint8_t, self, 0xc8) == 0 &&
                (uint8_t)CALL_THIS((*(uint32_t **)self)[1], self) == 0) {
                FIELD(uint32_t, self, 0xc0) = 0;
                FIELD(uint32_t, self, 0xc4) = 5;
                CALL_THIS(0x47fcb0, GAME_VAR(uint32_t, 0x5f33e4),
                          FIELD(uint32_t, self, 0xb0), FIELD(uint32_t, self, 0xb4));
            }
            CALL_CDECL(0x5c03d0, 0x10000002, 0);
        }

        {
            int32_t cnt = ((int32_t *)&GAME_VAR(int32_t, 0x5db798))[FIELD(uint32_t, self, 0x284)];
            int32_t j = 0;
            uint8_t *obj = self + 0xf0;
            while (j < cnt) {
                uint8_t *holder = (uint8_t *)FIELD(uint32_t, obj, 0x18);
                int32_t x = *(int32_t *)(holder + 4);
                int32_t q = x / 1000;
                int32_t r = x % 1000;
                CALL_THIS((*(uint32_t **)obj)[4], obj,
                          (uint32_t)q + FIELD(uint32_t, self, 0xa0),
                          (uint32_t)r + FIELD(uint32_t, self, 0xa4));
                CALL_THIS((*(uint32_t **)obj)[2], obj);
                j++;
                obj += 0xc8;
                cnt = ((int32_t *)&GAME_VAR(int32_t, 0x5db798))[FIELD(uint32_t, self, 0x284)];
            }
        }

        {
            int32_t cnt2 = ((int32_t *)&GAME_VAR(int32_t, 0x5db798))[FIELD(uint32_t, self, 0x284)];
            if (cnt2 > 0) {
                int32_t k = 0;
                while (FIELD(uint8_t, self, 0x1b4 + k * 0xc8) == 0) {
                    k++;
                    if (k >= cnt2) break;
                }
                if (k < cnt2) {
                    uint32_t idx = FIELD(uint32_t, self, 0xbc);
                    FIELD(uint32_t, self, 0x280 + idx * 4) = (uint32_t)k;
                    FIELD(uint32_t, self, 0xc0) = 0;
                    FIELD(uint32_t, self, 0xc4) = 3;
                    CALL_THIS(0x47fcb0, GAME_VAR(uint32_t, 0x5f33e4),
                              FIELD(uint32_t, self, 0xb0), FIELD(uint32_t, self, 0xb4));
                    CALL_CDECL(0x5c03d0, 0x10000001, 0);
                }
            }
        }
    }

    if ((uint8_t)CALL_THIS(0x5664a0, (uint8_t *)GAME_VAR(uint32_t, 0x5f33bc), 4) != 0)
        CALL_THIS(0x461610, self);
    if ((uint8_t)CALL_THIS(0x5664a0, (uint8_t *)GAME_VAR(uint32_t, 0x5f33bc), 3) != 0)
        CALL_THIS(0x461780, self);
    return CALL_THIS(0x461ab0, self);
}
