#include "../decomp.h"

/* selects and dispatches an event based on a global flag and card values */
GAME_FN(0x403800, CDECLCALL, void, sub_403800, (uint32_t param_1, uint32_t param_2)) {
    uint16_t v;

    if (param_1 == ((~GAME_VAR(uint8_t, Duel_Seats)) & 1)) {
        uint32_t id = CALL(Card_FromKind, param_2);
        v = (uint16_t)CALL(Card_Attack, id);
        if (v < 2000) return;

        id = CALL(Card_FromKind, param_2);
        v = (uint16_t)CALL(Card_Level, id);
        if (v <= 4) return;

        {
            uint32_t obj = CALL(new_54a1d0, 0xbc);
            if (obj != 0) {
                uint32_t res = CALL(sub_4166f0, (uint8_t *)obj, STR(0x5eb590, "bust_up/reaction04.txt"), 0x10000058, 1);
                CALL(sub_44bad0, res);
            } else {
                CALL(sub_44bad0, 0);
            }
        }
    } else {
        uint32_t id = CALL(Card_FromKind, param_2);
        v = (uint16_t)CALL(Card_Attack, id);
        if (v < 0x960) return;

        {
            uint32_t obj = CALL(new_54a1d0, 0x18);
            if (obj != 0) {
                CALL(sub_45cf80, (void *)obj, 1);
                FIELD(uint32_t, obj, 0x10) = 0x10000036;
                FIELD(uint32_t, obj, 0x14) = 0;
                FIELD(uint32_t, obj, 0x00) = 0x5da3fc;
                CALL(Sound_Play, 0x10000036, 0);
                CALL(sub_44bad0, obj);
            } else {
                CALL(sub_44bad0, 0);
            }
        }
    }
}
