#include "../decomp.h"

GAME_FN(0x5a92d0, CDECLCALL, uint32_t, Ask_DiscardRandom, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t idx = param_1 & 1;
    uint16_t w = FIELD(uint16_t, (void *)Player_HandCount, idx * 0xd44);

    if ((uint8_t)w == 0)
        return 1;

    uint16_t dat = GAME_VAR(uint16_t, Question_State);

    if ((dat & 0xfe00) == 0) {
        uint32_t old = GAME_VAR(uint32_t, Discard_Left);
        GAME_VAR(uint32_t, Discard_Left) = old ^ ((old ^ param_3) & 0xff);
        uint32_t nv = ((dat & 0xfe00) + 0x200) ^ (dat & 0x1ff);
        GAME_VAR(uint16_t, Question_State) = (uint16_t)nv;
        return 0;
    }

    if ((GAME_VAR(uint32_t, Discard_Left) & 0xff) == 0)
        return 1;

    uint32_t r = CALL(Rand_Range, (uint32_t)(w & 0xff));
    uint32_t base = (param_1 != 0) ? 0x8000 : 0;

    CALL(Event_Post, base | 0x21, 0, 0, 0);
    CALL(Event_Post, base | 0x8, param_1, ((r & 0xff) << 8) | 0xb, 0);
    CALL(Hand_Discard, param_1, r, param_2);

    uint32_t old2 = GAME_VAR(uint32_t, Discard_Left);
    GAME_VAR(uint32_t, Discard_Left) = old2 ^ (((old2 - 1) ^ old2) & 0xff);
    return 0;
}
