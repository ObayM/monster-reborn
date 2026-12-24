#include "../decomp.h"

/* state-dispatched callback that inspects a context record and runs logic for states 0x7d..0x80 */
typedef struct Ctx591760 {
    uint16_t word0;   /* 0x00 */
    uint8_t flag2;    /* 0x02 */
    uint8_t pad3;     /* 0x03 */
    uint8_t flags4;   /* 0x04 */
} Ctx591760;
_Static_assert(offsetof(Ctx591760, word0) == 0 &&
               offsetof(Ctx591760, flag2) == 2 &&
               offsetof(Ctx591760, flags4) == 4, "Ctx591760");

GAME_FN(0x591760, CDECLCALL, uint32_t, sub_591760, (Ctx591760 *ctx, uint32_t param_2)) {
    if ((ctx->flags4 & 4) != 0) {
        return 0;
    }

    switch (GAME_VAR(uint8_t, 0xA55C8A)) {
    case 0x7d: {
        int i = 0;
        do {
            uint32_t addr;
            uint32_t data;
            uint32_t flag;
            uint32_t arg2;
            uint32_t arg3;

            i += 1;
            addr = CALL_CDECL(0x40cd00, (uint32_t)i);
            data = *(uint32_t *)addr;
            flag = (uint32_t)(ctx->flag2 & 1);
            arg2 = (((uint32_t)(uint8_t)((int8_t)(data >> 24) * 2 +
                                         (int)((data >> 12) & 1))) << 8) |
                   flag | 0x1eu;
            arg3 = (addr & 0xffff0000u) | flag | 0x11cu;
            CALL_CDECL(0x5b9170, 0x8e, arg2, arg3, 0);
        } while (i < 3);
        return 0;
    }
    case 0x7e: {
        uint32_t v = CALL_CDECL(0x4022e0, (uint32_t)ctx->word0, 0) & 0xffffu;
        CALL_CDECL(0x40c940, (uint32_t)(ctx->flag2 & 1), 9, v);
        return 0x7d;
    }
    case 0x80: {
        uint32_t r = CALL_CDECL(0x583400, ctx, param_2, 0);
        if (r == 0) {
            return 0;
        }
        {
            uint16_t w = GAME_VAR(uint16_t, 0xA55C8A);
            uint8_t b = GAME_VAR(uint8_t, 0xA55C8A);
            GAME_VAR(uint16_t, 0xA55C8A) =
                (uint16_t)(w ^ (uint16_t)(uint8_t)((b - 1) ^ b));
        }
    }
    case 0x7f: {
        uint32_t r = CALL_CDECL(0x599e30, (uint32_t)(ctx->flag2 & 1), 0x60d, 0);
        if (r != 0) {
            CALL_CDECL(0x5bf800, 0x5a);
            return 0x7e;
        }
        break;
    }
    }
    return 0;
}
