#include "../decomp.h"

/* Reassigns a linked node, invokes a virtual handler with a temporary node, then removes a temporary sentinel. */
GAME_FN(0x494e40, THISCALL, void, sub_494e40, (uint8_t *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4)) {
    uint8_t *D = self + 0xc;
    volatile uint32_t *S = (volatile uint32_t *)&arg1;
    uint32_t L[4];

    if (D != (uint8_t *)&arg1) {
        uint32_t vt = *(uint32_t *)D;
        CALL_THIS(*(uint32_t *)(vt + 4), D);

        if (S[2] != 0) {
            uint32_t x;
            *(uint32_t *)(D + 8) = (uint32_t)S;
            x = S[3];
            *(uint32_t *)(D + 0xc) = x;
            *(uint32_t *)((uint8_t *)x + 8) = (uint32_t)D;
            S[3] = (uint32_t)D;
        }
        *(uint32_t *)(D + 4) = S[1];
    }

    L[0] = 0x5dbe40;
    if (*(uint32_t *)(D + 8) != 0) {
        uint32_t y, z;
        L[2] = (uint32_t)D;
        y = *(uint32_t *)(D + 0xc);
        L[3] = y;
        z = *(uint32_t *)(D + 0xc);
        *(uint32_t *)((uint8_t *)z + 8) = (uint32_t)L;
        *(uint32_t *)(D + 0xc) = (uint32_t)L;
    } else {
        L[2] = 0;
        L[3] = 0;
    }
    L[1] = *(uint32_t *)(D + 4);

    {
        uint32_t obj = CALL_THIS(0x477c20, self + 4);
        uint32_t ovt = *(uint32_t *)obj;
        CALL_THIS(*(uint32_t *)(ovt + 0x34), (uint8_t *)obj, L[0], L[1], L[2], L[3]);
    }

    S[0] = 0x5dbe40;
    {
        uint32_t x = S[2];
        if (x != 0) {
            if (x == (uint32_t)S) {
                uint32_t obj = S[1];
                if (obj != 0) {
                    uint32_t vt = *(uint32_t *)obj;
                    CALL_THIS(*(uint32_t *)vt, (uint8_t *)obj, 1);
                }
            } else {
                uint32_t p = S[3];
                *(uint32_t *)((uint8_t *)x + 0xc) = p;
                p = S[3];
                x = S[2];
                *(uint32_t *)((uint8_t *)p + 8) = x;
            }
        }
    }
}
