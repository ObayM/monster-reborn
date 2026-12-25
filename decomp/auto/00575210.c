#include "../decomp.h"

/* Handles a table-driven card/event action with several side-effect callbacks */
GAME_FN(0x575210, CDECLCALL, uint32_t, sub_575210, (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4, uint32_t param_5)) {
    uint8_t *tbl = &GAME_VAR(uint8_t, Place_Card);
    uint32_t idx = param_2 * 0x90u + (param_1 & 1u) * 0xd44u;
    uint16_t word0 = FIELD(uint16_t, tbl, idx);
    uint32_t cardid = (uint32_t)word0 & 0xfffu;

    if ((int32_t)param_2 >= 5) {
        return 0;
    }
    if (cardid == 0) {
        return 0;
    }

    uint16_t word6 = FIELD(uint16_t, tbl, idx + 6u);
    uint32_t A = (~(uint32_t)word6) & 1u;
    uint32_t B = ((uint32_t)word6 >> 1) & 1u;

    uint32_t build = ((((B ^ (param_3 & 0xffu)) & 1u) << 1) | A);
    build = (build << 4) | (param_2 & 0xfu);
    build = ((build & 0xffu) << 1) | (param_1 & 1u);

    uint16_t uvar8 = (uint16_t)((build << 8) | (param_2 & 0x80ffu));

    uint32_t dw = FIELD(uint32_t, tbl, idx);
    uint32_t calc = (((dw >> 12) & 1u) + (((dw >> 24) & 0x7fu) * 2u));
    calc ^= (uint32_t)(param_2 & 0xffu);
    calc &= 0xffu;

    uint16_t final_word = (uint16_t)(uvar8 ^ (uint16_t)calc);

    CALL(Event_Post_5b9170,
               ((param_1 != 0) ? 0x8000u : 0u) | 0x7fu,
               param_2,
               param_3,
               param_5);

    if (param_5 != 0) {
        CALL(Flags_CheckAndUpdate, param_1, param_2, 0x11u, 1u);
    }

    if ((param_3 == 0 && B != 0) || (param_3 != 0 && B == 0)) {
        int do_call = 0;

        if (A == 0) {
            uint32_t id = CALL(Card_Kind, cardid);
            if ((uint16_t)id == 0x5eu) {
                do_call = 1;
            }
        } else {
            uint32_t id = CALL(Card_Kind, cardid) & 0xffffu;
            if (id == 0x77u || id == 0xa1u || id == 0x1f0u) {
                do_call = 1;
            }
        }

        if (do_call) {
            uint32_t arg1 = ((((param_2 & 0x1fu) | (param_1 << 15)) | 0x1420u) << 16) | cardid;
            CALL(sub_5ba490, arg1, (uint32_t)(final_word & 0xffu), (uint32_t)final_word);
        }
    }

    if (param_4 != 0) {
        if (param_3 == 0) {
            return 1;
        }
        if (B == 0) {
            if (CALL(Card_IsSpecial_567620, cardid, 0) != 0) {
                if (CALL(Field_CountActiveBoth, 0x5fau) == 0) {
                    uint32_t arg1 = ((((param_2 & 0x1fu) | (param_1 << 15)) | 0x1420u) << 16) | cardid;
                    CALL(sub_5ba490, arg1, (uint32_t)(final_word & 0xffu), (uint32_t)final_word);
                }
            }
        }
    }

    if (param_3 != 0 && B != 0) {
        uint32_t flag = (uint32_t)(GAME_VAR(uint8_t, 0x00a577fa) & 1u);
        CALL(sub_598590, flag, 8u, (uint32_t)final_word);
    }

    return 1;
}
