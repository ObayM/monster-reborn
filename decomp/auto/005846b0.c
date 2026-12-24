#include "../decomp.h"

/* One state-machine step for the entity described by param_1; returns the next state code */
typedef struct {
    uint16_t w0; /* 0x00 */
    uint16_t w1; /* 0x02 */
    uint8_t  b4; /* 0x04 */
} StepArg_5846b0;
_Static_assert(offsetof(StepArg_5846b0, w0) == 0 && offsetof(StepArg_5846b0, w1) == 2 && offsetof(StepArg_5846b0, b4) == 4, "StepArg_5846b0");

GAME_FN(0x5846b0, CDECLCALL, uint32_t, sub_5846b0, (StepArg_5846b0 *param_1, uint32_t param_2)) {
    if ((param_1->b4 & 4) != 0)
        return 0;

    switch (GAME_VAR(uint8_t, 0xa55c8a)) {
    case 0x7d:
        if (CALL_CDECL(0x40cac0) == 2) {
            uint32_t w = param_1->w1;
            CALL_CDECL(0x5b9170, ((w & 1u) << 15) | 0x60u, 0, 0, 0);
        }
        return 0;
    case 0x7e: {
        uint32_t r;
        CALL_CDECL(0x40cab0);
        r = CALL_CDECL(0x40cac0);
        if (r == 1) {
            r = CALL_CDECL(0x40cab0);
            r = CALL_CDECL(0x56d100, (uint32_t)(param_1->w1 & 1u), r);
            r = CALL_CDECL(0x40cab0, 1, 1, 0xb, r);
            CALL_CDECL(0x5adb10, (uint32_t)(param_1->w1 & 1u), r);
        } else if (r == 2) {
            r = CALL_CDECL(0x40cab0, 1, 1, 0xd, (uint32_t)(param_1->w1 & 1u));
            CALL_CDECL(0x5adb10, (uint32_t)(param_1->w1 & 1u), r);
        }
        return 0x7d;
    }
    case 0x7f: {
        uint32_t v = CALL_CDECL(0x4022e0, (uint32_t)param_1->w0, 0);
        CALL_CDECL(0x40c940, (uint32_t)(param_1->w1 & 1u), 6, v & 0xffffu);
        return 0x7e;
    }
    case 0x80:
        if (CALL_CDECL(0x57f640, (uint32_t)param_1, param_2, 0) != 0) {
            if (CALL_CDECL(0x599e30, (uint32_t)(param_1->w1 & 1u), 0x13d, 0) != 0) {
                uint32_t g = GAME_VAR(uint32_t, 0xa54e5c);
                int32_t n, i;
                if (((((g >> 1) & 3) >> (param_1->w1 & 1u)) & 1) == 0) {
                    CALL_CDECL(0x5bf800, 0x19);
                    return 0x7f;
                }
                n = (int32_t)CALL_CDECL(0x599e30, (uint32_t)(param_1->w1 & 1u), 0x13d, 0);
                for (i = 0; i < n; i++) {
                    uint32_t rv = CALL_CDECL(0x4022e0, (uint32_t)(*(const uint16_t *)(0xa582a4u + (uint32_t)i * 4u) & 0xfffu), 0) & 0xffffu;
                    if (rv == 0x3e) {
                        CALL_CDECL(0x40caa0, (uint32_t)i);
                        return 0x7e;
                    }
                }
                for (i = 0; i < n; i++) {
                    uint32_t rv = CALL_CDECL(0x4022e0, (uint32_t)(*(const uint16_t *)(0xa582a4u + (uint32_t)i * 4u) & 0xfffu), 0) & 0xffffu;
                    if (rv == 0x4e1) {
                        CALL_CDECL(0x40caa0, (uint32_t)i);
                        return 0x7e;
                    }
                }
                for (i = 0; i < n; i++) {
                    uint32_t rv = CALL_CDECL(0x4022e0, (uint32_t)(*(const uint16_t *)(0xa582a4u + (uint32_t)i * 4u) & 0xfffu), 0) & 0xffffu;
                    if (rv == 0x3d) {
                        CALL_CDECL(0x40caa0, (uint32_t)i);
                        return 0x7e;
                    }
                }
                CALL_CDECL(0x5af5a0, (uint32_t)(param_1->w1 & 1u), (uint32_t)param_1->w0, 0);
                return 0x7e;
            } else {
                uint32_t g = GAME_VAR(uint32_t, 0xa54e5c);
                if (((((g >> 1) & 3) >> (param_1->w1 & 1u)) & 1) == 0) {
                    CALL_CDECL(0x5bf800, 0x15);
                    return 1;
                }
            }
        }
        return 0;
    default:
        return 0;
    }
}
