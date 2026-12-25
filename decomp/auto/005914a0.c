#include "../decomp.h"

/* state-machine step; returns next state (0x7c..0x80) or 0 */
GAME_FN(0x5914a0, CDECLCALL, uint16_t, sub_5914a0, (void *param_1)) {
    uint32_t uVar3 = CALL(Effect_GetTarget, param_1, 0);
    uint32_t uVar4 = (uVar3 >> 8) & 0xff;
    uint32_t lo = uVar3 & 0xff;

    if ((FIELD(uint8_t, param_1, 4) & 4) != 0) {
        return 0;
    }
    switch (GAME_VAR(uint8_t, Ask_RunStep)) {
    case 0x7c:
        CALL(Trigger_Release);
        return 0;
    case 0x7d: {
        int32_t iVar5 = (int32_t)CALL(sub_5919b0, (uint32_t)FIELD(uint16_t, param_1, 8));
        uint32_t bit = FIELD(uint8_t, param_1, 2) & 1;
        uint32_t hi = (uint32_t)GAME_VAR(uint16_t, Ask_RunStep) >> 8;
        CALL(Summon_SpecialAsk, bit, Selection_Cards + hi * 4u, 1, 0x20, 0xe, bit);
        uint32_t w = (uint32_t)GAME_VAR(uint16_t, Ask_RunStep);
        uint32_t l = (uint32_t)GAME_VAR(uint8_t, Ask_RunStep) & 0xff;
        uint32_t nv = ((w & 0xff00u) + 0x100u) ^ l;
        GAME_VAR(uint16_t, Ask_RunStep) = (uint16_t)nv;
        uint32_t newhi = (nv & 0xffffu) >> 8;
        return 0x7c + ((int32_t)newhi < iVar5 ? 1u : 0u);
    }
    case 0x7e:
        if (GAME_VAR(uint16_t, Dialog_Answer) != 0) {
            GAME_VAR(uint16_t, Ask_RunStep) = (uint16_t)(GAME_VAR(uint16_t, Ask_RunStep) & 0xff);
            CALL(Trigger_Hold);
            return 0x7d;
        }
        return 0;
    case 0x7f: {
        int32_t iVar5 = (int32_t)CALL(sub_5919b0, (uint32_t)FIELD(uint16_t, param_1, 8));
        uint32_t bit = FIELD(uint8_t, param_1, 2) & 1;
        if (CALL(Player_CanSpecialSummon, bit) == 0) return 0;
        bit = FIELD(uint8_t, param_1, 2) & 1;
        int32_t iVar6 = (int32_t)CALL(Field_CountFreeZones, bit);
        if (iVar6 < iVar5) return 0;
        bit = FIELD(uint8_t, param_1, 2) & 1;
        uint32_t word2 = (uint32_t)FIELD(uint16_t, param_1, 8);
        if ((int32_t)CALL(Selection_Build, bit, 0x60a, word2) != iVar5) return 0;
        uint32_t b = (uint32_t)GAME_VAR(uint8_t, Duel_Seats) & 0xff;
        uint32_t sh = FIELD(uint8_t, param_1, 2) & 1;
        uint32_t v = ((b >> 1) & 3) >> (sh & 31);
        if ((v & 1) != 0) {
            GAME_VAR(uint16_t, Dialog_Answer) = 1;
            return 0x7e;
        }
        CALL(Dialog_SetText, 0x59);
        CALL(Dialog_SetKind, 1, 0);
        return 0x7e;
    }
    case 0x80: {
        if (CALL(Effect_TargetIsThere, param_1, 0, 0) == 0) return 0;
        if (CALL(Target_DeFusion, param_1, uVar3) == 0) return 0;
        uint32_t addr = Place_Card + uVar4 * 0x90u + (lo & 1) * 0xd44u;
        uint16_t w = (uint16_t)(FIELD(uint16_t, (void *)addr, 0) & 0xfff);
        FIELD(uint16_t, param_1, 8) = w;
        CALL(Place_ReturnToDeckBy, param_1, lo, uVar4);
        uint32_t edx = FIELD(uint8_t, param_1, 2) & 1;
        uint32_t eax = (FIELD(uint32_t, (void *)addr, 0) >> 12) & 1;
        if (edx != eax) return 0;
        uint32_t r = CALL(Card_CanBeRevived, addr);
        return (r != 0) ? 0x7f : 0;
    }
    default:
        return 0;
    }
}
