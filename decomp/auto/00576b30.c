#include "../decomp.h"

/* validates and applies a card action, posting events and updating card/global state */
GAME_FN(0x576b30, CDECLCALL, uint32_t, sub_576b30_576b30,
        (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4, uint32_t param_5)) {
    uint32_t side = param_1 & 1u;
    uint32_t card_offset = param_2 * 0x90u + side * 0xd44u;
    uint8_t *card = (uint8_t *)(0x00a55d74u + card_offset);
    uint32_t card_id = FIELD(uint16_t, card, 0) & 0xfffu;
    uint32_t r20 = CALL_CDECL(0x4025d0, param_5);

    if ((((uint16_t)r20 == 0x16u) && (CALL_CDECL(0x56c460, param_1, param_2) != 0u)) ||
        ((param_3 != 0xeu && param_3 != 0xfu &&
          ((FIELD(uint8_t, card, 0x8c) & 4u) != 0u))) ||
        card_id == 0u) {
        return 0u;
    }

    uint32_t mask = 1u << (((param_1 << 4) + param_2) & 31u);
    if ((GAME_VAR(uint32_t, 0xa577f0) & mask) != 0u) {
        return 0u;
    }

    uint32_t x34 = (~param_4 >> 3) & 1u;
    uint32_t p4_bit1 = (param_4 >> 1) & 1u;
    uint32_t p3 = param_3;
    uint32_t bVar3 = 0u;

    if (p3 == 0xeu) {
        uint16_t idv = (uint16_t)CALL_CDECL(0x4022e0, card_id);
        if (idv < 0x780u) {
            bVar3 = 1u;
        } else {
            idv = (uint16_t)CALL_CDECL(0x4022e0, card_id);
            bVar3 = (idv > 0x783u) ? 1u : 0u;
        }
    }

    uint32_t card_val = FIELD(uint32_t, card, 0);
    uint32_t edi = ((((card_val >> 12) & 1u) + (((card_val >> 24) & 0x7fu) * 2u)) & 0xffu);

    if (p3 == 0xeu && (param_4 & 0x10000u) != 0u) {
        p3 = 0xfu;
        bVar3 = 0u;
    }

    uint32_t flags_word = FIELD(uint16_t, card, 6);
    uint32_t built;
    built = (x34 == 0u) ? 1u : 0u;
    built = (built << 4) | (p3 & 0xfu);
    built = (built << 1) | ((param_4 ^ param_1) & 1u);
    built = (built << 2) | (flags_word & 2u);
    built = (built << 1) | p4_bit1;
    built = (built << 1) | (flags_word & 1u);
    built = (built << 4) | (param_2 & 0xfu);
    built = (built << 1) | side;
    built <<= 8;
    edi = (edi & 0xff8080ffu) | built;

    GAME_VAR(uint32_t, 0xa577f0) = GAME_VAR(uint32_t, 0xa577f0) | mask;

    if ((param_4 & 0x1000u) != 0u) {
        uint32_t p1 = ((param_1 != 0u) ? 0x8000u : 0u) | 0x95u;
        uint32_t p3arg = (bVar3 == 0u) ? 1u : 0u;
        CALL_CDECL(0x5b9170, p1, param_2, p3arg, 0u);
    } else if (p4_bit1 != 0u) {
        uint32_t p3arg = (bVar3 != 0u) ? 1u : 0x10u;
        uint32_t p1 = ((param_1 != 0u) ? 0x8000u : 0u) | 0x79u;
        CALL_CDECL(0x5b9170, p1, param_2, p3arg, param_4);
    } else if ((int32_t)p3 <= 10) {
        uint32_t hi = (param_1 != 0u) ? 0x8000u : 0u;
        uint32_t bit17;
        uint32_t low_p1;
        uint32_t arg2;
        uint32_t arg3;

        CALL_CDECL(0x5b9170, hi | 0x8du, param_2, 1u, 0u);

        bit17 = ((param_4 & 0x20000u) != 0u) ? 1u : 0u;
        low_p1 = param_1 & 0xffu;
        arg2 = ((param_2 & 0xffu) << 8) | low_p1;
        arg3 = ((p3 & 0xffu) << 8) | ((bit17 ^ low_p1) & 0xffu);
        CALL_CDECL(0x5b9170, hi | 0x83u, arg2, arg3, 0u);
    } else {
        uint16_t idv = (uint16_t)CALL_CDECL(0x4022e0, card_id);
        uint32_t in_range = 0u;

        if (idv >= 0x780u) {
            idv = (uint16_t)CALL_CDECL(0x4022e0, card_id);
            if (idv <= 0x783u) {
                in_range = 1u;
            }
        }

        if (in_range) {
            uint32_t p1 = ((param_1 != 0u) ? 0x8000u : 0u) | 0x79u;
            CALL_CDECL(0x5b9170, p1, param_2, 1u, 0u);
        } else {
            uint32_t bit17 = ((param_4 & 0x20000u) != 0u) ? 1u : 0u;
            uint32_t card_bit = (FIELD(uint32_t, card, 0) >> 12) & 1u;
            uint32_t x = bit17 ^ card_bit;
            uint32_t sel = p3 - 0xbu;
            uint32_t bVar10 = 0u;
            uint32_t edx0;
            uint32_t dx_upper;
            uint32_t ecx1;
            uint32_t arg3;
            uint32_t arg2;

            if (sel <= 4u) {
                if (sel == 0u) {
                    uint32_t sx = x & 1u;
                    edx0 = 0x351u * sx;
                    bVar10 = *(uint8_t *)(0x00a55d68u + sx * 0xd44u);
                } else if (sel == 2u) {
                    edx0 = sel;
                    bVar10 = 0u;
                } else {
                    edx0 = sel;
                    bVar10 = 1u;
                }
            } else {
                edx0 = sel;
                bVar10 = 0u;
            }

            dx_upper = edx0 & 0xffff0000u;
            ecx1 = ((bVar10 & 0xffu) << 7) | dx_upper | (p3 & 0x7fu);
            arg3 = (ecx1 << 1) | (x & 1u);
            arg2 = (((dx_upper | (param_2 & 0x7fu)) << 1) |
                    (arg3 & 0xffff0000u) | (param_1 & 1u));
            CALL_CDECL(0x5b9170, 0x8fu, arg2, arg3, param_4);
        }
    }

    if (bVar3 != 0u) {
        uint32_t card_bit = (FIELD(uint32_t, card, 0) >> 12) & 1u;
        CALL_CDECL(0x59d6e0, card_bit, 1u);
    }

    if ((int32_t)p3 > 10) {
        uint16_t idv;

        CALL_CDECL(0x576f40, edi, card);

        idv = (uint16_t)CALL_CDECL(0x4022e0, card_id);
        if (idv < 0x780u) {
            uint32_t sel = (uint32_t)(GAME_VAR(uint8_t, 0xa577fa) & 1u);
            CALL_CDECL(0x598590, sel, 0x1cu, edi);
        } else {
            idv = (uint16_t)CALL_CDECL(0x4022e0, card_id);
            if (idv > 0x783u) {
                uint32_t sel = (uint32_t)(GAME_VAR(uint8_t, 0xa577fa) & 1u);
                CALL_CDECL(0x598590, sel, 0x1cu, edi);
            }
        }
    }

    CALL_CDECL(0x577280, card, param_1, param_2, param_4);
    return 1u;
}
