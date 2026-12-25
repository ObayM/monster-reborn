#include "../decomp.h"

/* 1 hand, 2 face-down spells and traps, 4 face-up spells, 8 face-up traps, 0x10 face-down, 0x20 face-up monsters, 0x40 attack, 0x80 defense position, the other player's 16 bits higher */
GAME_FN(0x5aa180, CDECLCALL, uint32_t, Place_MatchesMask, (uint32_t param_1, int32_t param_2, int32_t param_3, uint32_t param_4)) {
    uint8_t *p = (uint8_t *)param_4;
    uint32_t t = param_4;
    uint32_t a = param_1 & 1;
    uint32_t sh;
    uint32_t v;

    if (param_2 < 10) {
        p = (uint8_t *)(Place_Card + (uint32_t)(param_3 + param_2) * 0x90 + a * 0xd44);
        t = CALL(Card_Type, (uint32_t)(*(uint16_t *)p & 0xfff));
    }

    switch (param_2) {
    case 0: {
        int b1 = 0, b2 = 0;
        sh = (param_1 == ((uint8_t)~GAME_VAR(uint8_t, Duel_Seats) & 1)) << 4;
        if ((param_4 & (0xf0u << sh)) == 0) return 0;
        if ((*(uint32_t *)p & 0xfff) == 0) return 0;
        if ((param_4 & (0x20u << sh)) && (p[6] & 2)) b2 = 1;
        if ((param_4 & (0x10u << sh)) && !(p[6] & 2)) b2 = 1;
        if ((param_4 & (0x80u << sh)) && (p[6] & 1)) b1 = 1;
        if ((((param_4 & (0x40u << sh)) && !(p[6] & 1)) || b1) && b2) return 1;
        return 0;
    }
    case 5: {
        uint32_t u;
        sh = (param_1 == ((uint8_t)~GAME_VAR(uint8_t, Duel_Seats) & 1)) << 4;
        u = (0xeu << sh) & param_4;
        if (u == 0) return 0;
        if ((*(uint32_t *)p & 0xfff) == 0) return 0;
        if ((p[6] & 2) == 0) {
            return ((2u << sh) & param_4) != 0;
        }
        if (u != ((2u << sh) & 0xffffu)) {
            uint32_t k = t & 0xffff;
            uint32_t m;
            if (k == 0x15) {
                m = 8;
            } else {
                m = 4;
            }
            return ((m << sh) & param_4) != 0;
        }
        return 0;
    }
    case 10: {
        uint32_t base = FieldPlace_Card + a * 0xd44;
        uint16_t f;
        int b1 = 0;
        uint8_t e = GAME_VAR(uint8_t, Duel_Seats);
        if ((*(uint32_t *)base & 0xfff) == 0) return 0;
        f = (uint16_t)(*(uint16_t *)(FieldPlace_Flags + a * 0xd44) & 2);
        if (f) {
            sh = (param_1 == ((uint8_t)~e & 1)) << 4;
            if (param_4 & (4u << sh)) b1 = 1;
        }
        if (!f) {
            sh = (param_1 == ((uint8_t)~e & 1)) << 4;
            if (param_4 & (2u << sh)) return 1;
        }
        if (b1) return 1;
        return 0;
    }
    case 0xb:
        sh = (param_1 == ((uint8_t)~GAME_VAR(uint8_t, Duel_Seats) & 1)) << 4;
        if ((param_4 & (1u << sh)) == 0) return 0;
        v = *(uint8_t *)(Player_HandCount + a * 0xd44);
        if (param_3 < (int32_t)v) return 1;
        return 0;
    }
    return 0;
}
