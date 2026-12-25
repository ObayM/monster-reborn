#include "../decomp.h"

/* Lady Panther, Crimson Sentry, Emperor Sem and The Forgiving Maiden */
GAME_FN(0x5901a0, CDECLCALL, uint16_t, Run_TakeBackFromGrave, (uint8_t *param)) {
    uint16_t w1 = FIELD(uint16_t, param, 2);
    if ((w1 & 0x3000) != 0x2000) {
        uint16_t w0 = FIELD(uint16_t, param, 0);
        uint32_t esi = (((uint32_t)w1 >> 14) & 1u) ^ ((uint32_t)w1 & 1u);
        CALL(Player_AddMark, esi, (uint32_t)w0, 3);
        uint32_t b = ((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3u;
        uint16_t ax = (uint16_t)b;
        ax = (uint16_t)((uint32_t)ax >> (esi & 31u));
        if (((uint8_t)~ax & 1u) != 0) {
            CALL(Dialog_SetText, 0x9c);
        }
        return 0;
    }

    uint8_t mode = GAME_VAR(uint8_t, Ask_RunStep);
    if (mode == 0x7e) {
        uint32_t id = CALL(Card_Kind, (uint32_t)FIELD(uint16_t, param, 0)) & 0xffffu;
        uint32_t diff = id - 0x596u;
        if (diff > 0xeu) return 0;
        switch (id) {
        case 0x596: {
            uint32_t v1 = FIELD(uint32_t, (uint8_t *)CALL(Table_GetEntry), 0);
            uint32_t v2 = FIELD(uint32_t, (uint8_t *)CALL(Table_GetEntry), 0);
            uint32_t val = ((v2 >> 12) & 1u) + ((v1 >> 24) & 0x7fu) * 2u;
            uint32_t flag = (uint32_t)(FIELD(uint16_t, param, 2) & 1u);
            CALL(Grave_ToDeck, flag, val, 1);
            return 0;
        }
        case 0x599:
        case 0x59f: {
            uint32_t v1 = FIELD(uint32_t, (uint8_t *)CALL(Table_GetEntry), 0);
            uint32_t v2 = FIELD(uint32_t, (uint8_t *)CALL(Table_GetEntry), 0);
            uint32_t val = ((v2 >> 12) & 1u) + ((v1 >> 24) & 0x7fu) * 2u;
            uint32_t flag = (uint32_t)(FIELD(uint16_t, param, 2) & 1u);
            CALL(Grave_ToDeck, flag, val, 0);
            return 0;
        }
        case 0x5a4: {
            uint32_t u = CALL(Table_GetEntry);
            uint32_t flag = (uint32_t)(FIELD(uint16_t, param, 2) & 1u);
            CALL(Grave_ToHandBy, (uint32_t)param, flag, u);
            return 0;
        }
        default:
            return 0;
        }
    }
    if (mode == 0x7f) {
        uint32_t id = CALL(Card_Kind, (uint32_t)FIELD(uint16_t, param, 0)) & 0xffffu;
        uint32_t flag = (uint32_t)(FIELD(uint16_t, param, 2) & 1u);
        CALL(Selection_Open, flag, 6, id, 0);
        return 0x7e;
    }
    if (mode == 0x80) {
        uint32_t cid = CALL(Card_Kind, (uint32_t)FIELD(uint16_t, param, 0));
        uint32_t flag = (uint32_t)(FIELD(uint16_t, param, 2) & 1u);
        uint32_t built = CALL(Selection_Build, flag, cid, 0);
        if (built == 0) return 0;
        uint16_t w1b = FIELD(uint16_t, param, 2);
        uint16_t dx = (uint16_t)(((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3u);
        dx = (uint16_t)((uint32_t)dx >> ((uint32_t)w1b & 1u));
        if ((dx & 1u) != 0) {
            uint32_t flag2 = (uint32_t)(w1b & 1u);
            CALL(Cpu_PickCard, flag2, (uint32_t)FIELD(uint16_t, param, 0), 0);
            return 0x7e;
        }
        uint32_t id = CALL(Card_Kind, (uint32_t)FIELD(uint16_t, param, 0)) & 0xffffu;
        uint32_t diff = id - 0x596u;
        if (diff > 0xeu) return 0x7f;
        switch (id) {
        case 0x596:
        case 0x599:
            CALL(Dialog_SetText, 0x4c);
            return 0x7f;
        case 0x59f:
            CALL(Dialog_SetText, 0x4e);
            return 0x7f;
        case 0x5a4:
            CALL(Dialog_SetText, 0x4d);
            return 0x7f;
        default:
            return 0x7f;
        }
    }
    return 0;
}
