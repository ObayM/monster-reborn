#include "../decomp.h"

typedef struct Cmd Cmd;
struct Cmd {
    uint16_t w0;    /* 0x00 */
    uint16_t w1;    /* 0x02 */
    uint8_t  flags; /* 0x04 */
};
_Static_assert(offsetof(Cmd, w0) == 0 && offsetof(Cmd, w1) == 2 && offsetof(Cmd, flags) == 4, "Cmd");

/* dispatches script opcodes 0x7c..0x80 */
GAME_FN(0x58add0, CDECLCALL, uint16_t, sub_58add0, (Cmd *cmd)) {
    if ((cmd->flags & 4) != 0) return 0;

    uint32_t op = (uint32_t)GAME_VAR(uint8_t, Ask_RunStep);
    uint32_t idx = op - 0x7cu;
    if (idx > 4) return 0;

    switch (idx) {
    case 0: {
        uint32_t v = (((uint32_t)cmd->w1 & 1u) << 15) | 0x60u;
        CALL(Event_Post, v, 1u, 0u, 0u);
        return 1;
    }
    case 1: {
        uint16_t *p = (uint16_t *)CALL(Table_GetEntry);
        uint32_t uv = (uint32_t)(*p & 0xfffu);
        uv = CALL(Card_Kind, uv);
        uint32_t cond = CALL(CardBank_FindAndPost, (uint32_t)(((uint8_t *)cmd)[2] & 1u), uv);
        if (cond != 0) {
            p = (uint16_t *)CALL(Table_GetEntry);
            CALL(Event_ShowFlip, (uint32_t)(((uint8_t *)cmd)[2] & 1u),
                       (uint32_t)(*p & 0xfffu));
            uint32_t tab = ((uint32_t)(((uint8_t *)cmd)[2] & 1u)) * 0xd44u;
            uint32_t b = (uint32_t)(*(uint8_t *)((uint8_t *)Player_HandCount + tab));
            p = (uint16_t *)CALL(Table_GetEntry);
            uint32_t uv2 = (uint32_t)(*p & 0xfffu);
            uv2 = CALL(Card_Kind, uv2);
            uint32_t v = (((uint32_t)cmd->w1 & 1u) << 15) | 0x1fu;
            CALL(Event_Post, v, uv2, b, 0u);
        }
        return 0x7c;
    }
    case 2: {
        uint32_t a = (uint32_t)cmd->w0;
        uint32_t r = (uint32_t)(uint16_t)CALL(Card_Kind, a);
        uint32_t sel = (uint32_t)(((uint8_t *)cmd)[2] & 1u);
        CALL(Selection_Open, sel, 6u, r, 0u);
        return 0x7d;
    }
    case 3: {
        if (GAME_VAR(uint16_t, Dialog_Answer) != 0) {
            CALL(Dialog_SetText, 0x33u);
            return 0x7e;
        }
        return 0;
    }
    case 4: {
        uint32_t a = (uint32_t)cmd->w0;
        uint32_t res = CALL(Card_Kind, a);
        uint32_t sel = (uint32_t)(((uint8_t *)cmd)[2] & 1u);
        uint32_t cond = CALL(Selection_Build, sel, res, 0u);
        if (cond != 0) {
            uint32_t sel2 = ((uint32_t)cmd->w1) & 1u;
            uint32_t bits = (GAME_VAR(uint32_t, Duel_Seats) >> 1) & 3u;
            if (((bits >> (sel2 & 31u)) & 1u) != 0) {
                uint32_t sel3 = (uint32_t)(((uint8_t *)cmd)[2] & 1u);
                CALL(Cpu_PickCard, sel3, (uint32_t)cmd->w0, 0u);
                return 0x7d;
            }
            uint32_t a2 = (uint32_t)cmd->w0;
            uint32_t r2 = (uint32_t)(uint16_t)CALL(Card_Kind, a2);
            uint32_t code;
            if (r2 == 0x455u) {
                code = 0x31u;
            } else if (r2 == 0x462u) {
                code = 0x32u;
            } else {
                return 0;
            }
            CALL(Dialog_SetText, code);
            CALL(Dialog_SetKind, 1u, 0u);
            return 0x7f;
        } else {
            uint32_t sel2 = ((uint32_t)cmd->w1) & 1u;
            uint32_t bits = (GAME_VAR(uint32_t, Duel_Seats) >> 1) & 3u;
            if (((bits >> (sel2 & 31u)) & 1u) == 0) {
                CALL(Dialog_SetText, 0x15u);
                return 1;
            }
            return 0;
        }
    }
    }
    return 0;
}
