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

GAME_FN(0x591760, CDECLCALL, uint16_t, Run_BurialFromDifferentDimension, (Ctx591760 *ctx, uint32_t param_2)) {
    if ((ctx->flags4 & 4) != 0) {
        return 0;
    }

    switch (GAME_VAR(uint8_t, Ask_RunStep)) {
    case 0x7d: {
        int i = 0;
        do {
            uint32_t addr;
            uint32_t data;
            uint32_t flag;
            uint32_t arg2;
            uint32_t arg3;

            i += 1;
            addr = CALL(sub_40cd00, (uint32_t)i);
            data = *(uint32_t *)addr;
            flag = (uint32_t)(ctx->flag2 & 1);
            arg2 = (((uint32_t)(uint8_t)((int8_t)(data >> 24) * 2 +
                                         (int)((data >> 12) & 1))) << 8) |
                   flag | 0x1eu;
            arg3 = (addr & 0xffff0000u) | flag | 0x11cu;
            CALL(Event_Post, 0x8e, arg2, arg3, 0);
        } while (i < 3);
        return 0;
    }
    case 0x7e: {
        uint32_t v = CALL(Card_Kind, (uint32_t)ctx->word0) & 0xffffu;
        CALL(Selection_Open, (uint32_t)(ctx->flag2 & 1), 9, v, 0);
        return 0x7d;
    }
    case 0x80: {
        uint32_t r = CALL(CanUse_BurialFromDifferentDimension, ctx, param_2, 0);
        if (r == 0) {
            return 0;
        }
        {
            uint16_t w = GAME_VAR(uint16_t, Ask_RunStep);
            uint8_t b = GAME_VAR(uint8_t, Ask_RunStep);
            GAME_VAR(uint16_t, Ask_RunStep) =
                (uint16_t)(w ^ (uint16_t)(uint8_t)((b - 1) ^ b));
        }
    }
    case 0x7f: {
        uint32_t r = CALL(Selection_Build, (uint32_t)(ctx->flag2 & 1), 0x60d, 0);
        if (r != 0) {
            CALL(Dialog_SetText, 0x5a);
            return 0x7e;
        }
        break;
    }
    }
    return 0;
}
