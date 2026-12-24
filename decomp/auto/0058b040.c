#include "../decomp.h"

typedef struct ActionParam {
    uint16_t id;    /* 0x00 */
    uint16_t value; /* 0x02 */
    uint8_t  flags; /* 0x04 */
} ActionParam;
_Static_assert(offsetof(ActionParam, id) == 0, "id");
_Static_assert(offsetof(ActionParam, value) == 2, "value");
_Static_assert(offsetof(ActionParam, flags) == 4, "flags");

/* advances the card/action state machine and returns the next state */
GAME_FN(0x58b040, CDECLCALL, uint16_t, sub_58b040, (ActionParam *param)) {
    uint8_t buffer[256] = {0};
    uint8_t state;

    if (param->flags & 4) {
        return 0;
    }

    state = GAME_VAR(uint8_t, 0xa55c8a);
    switch (state) {
    case 0x1a:
    case 0x7e:
        if (GAME_VAR(uint32_t, 0xa558b4) != 0) {
            uint32_t p = (uint32_t)(param->value & 1);
            uint32_t id = (uint32_t)param->id;
            CALL_CDECL(0x568fa0, p, id, 0xa55c90u);
            return 0x7d;
        }
        goto LAB_0058b25a;

    case 0x1b:
        goto LAB_0058b167;

    case 100:
        CALL_CDECL(0x5b9170, ((uint32_t)param->value << 15) | 0x60u, 1, 0, 0);
        /* fallthrough */
    case 99:
        CALL_CDECL(0x579890);
        return 0;

    case 0x7d: {
        uint32_t r = CALL_CDECL(0x4022e0, (uint32_t)param->id);
        int16_t s = (int16_t)r;
        if (s == 0x45a) {
            uint32_t p = (uint32_t)(param->value & 1);
            CALL_CDECL(0x5ada20, p, 0xa55c90u, 1, 0, 0, 0xd, p);
            return 0x1b;
        }
        if (s == 0x45b) {
            uint32_t p = (uint32_t)(param->value & 1);
            CALL_CDECL(0x5ada20, p, 0xa55c90u, 0, 1, 0, 0xd, p);
            return 0x1b;
        }
        if (s == 0x51b) {
            uint32_t p = (uint32_t)(param->value & 1);
            CALL_CDECL(0x5ada20, p, 0xa55c90u, 0, 1, 0, 0xd, p);
            return 100;
        }
        return 0x1b;
    }

    case 0x80: {
        uint32_t r = CALL_CDECL(0x4022e0, (uint32_t)param->id);
        int16_t s = (int16_t)r;
        if (s == 0x45a) {
            uint32_t p = (uint32_t)(param->value & 1);
            CALL_CDECL(0x5784e0, 1u - p, 500);
        } else if (s == 0x45b) {
            uint32_t p = (uint32_t)(param->value & 1);
            CALL_CDECL(0x5787f0, p, 1000);
        }
        return 0x7f;
    }

    case 0x7f:
        break;

    default:
        return 0;
    }

    if (CALL_CDECL(0x56a000, (uint32_t)(param->value & 1)) == 0) {
        return 0;
    }
    if (CALL_CDECL(0x570b40, (uint32_t)(param->value & 1)) == 0) {
        return 0;
    }
    {
        uint32_t x = (GAME_VAR(uint32_t, 0xa54e5c) >> 1) & 3u;
        int idx = (int)(param->value & 1);
        if (((x >> (idx & 31)) & 1u) == 0) {
            uint32_t r = CALL_CDECL(0x4022e0, (uint32_t)param->id);
            if (CALL_CDECL(0x599e30, (uint32_t)(param->value & 1), r, 0) == 0) {
                CALL_CDECL(0x5bf800, 0x15);
                return 1;
            }
        }
    }
    CALL_CDECL(0x579810);

LAB_0058b167:
    if (CALL_CDECL(0x56a000, (uint32_t)(param->value & 1)) == 0) {
        goto LAB_0058b25a;
    }
    {
        uint32_t r = CALL_CDECL(0x4022e0, (uint32_t)param->id);
        if (CALL_CDECL(0x599e30, (uint32_t)(param->value & 1), r, 0) == 0) {
            goto LAB_0058b25a;
        }
        uint32_t x = (GAME_VAR(uint32_t, 0xa54e5c) >> 1) & 3u;
        int idx = (int)(param->value & 1);
        if (((x >> (idx & 31)) & 1u) != 0) {
            GAME_VAR(uint32_t, 0xa558b4) = 1;
            return 0x7e;
        }
        {
            int16_t s = (int16_t)CALL_CDECL(0x4022e0, (uint32_t)param->id);
            uint32_t u4;
            uint32_t fmt;
            if (s == 0x45a) {
                u4 = CALL_CDECL(0x402290, (uint32_t)param->id);
                fmt = 0x35;
            } else if (s == 0x45b || s == 0x51b) {
                u4 = CALL_CDECL(0x402290, (uint32_t)param->id);
                fmt = 0x34;
            } else {
                goto LAB_0058b21f;
            }
            CALL_CDECL(0x5bdf40, (uint32_t)(uintptr_t)buffer, fmt, u4);
        }
    }

LAB_0058b21f:
    CALL_CDECL(0x5bf800, (uint32_t)(uintptr_t)buffer);
    CALL_CDECL(0x5bf9a0, 1, 0);
    return (uint32_t)GAME_VAR(uint8_t, 0xa55c8a) - 1;

LAB_0058b25a:
    return (uint32_t)((GAME_VAR(uint8_t, 0xa55c8a) < 100) + 99);
}
