#include "../decomp.h"

GAME_FN(0x56c870, CDECLCALL, uint32_t, Grave_RemoveCard, (uint32_t param_1, const uint32_t *param_2)) {
    uint32_t sel = param_1 & 1;
    int32_t idx = (int32_t)*(const uint8_t *)(ADDR(Player_GraveCount) + sel * 0xd44) - 1;
    uint32_t *p;
    if (idx < 0)
        return 0;
    p = (uint32_t *)(ADDR(Player_Grave) + sel * 0xd44 + (uint32_t)idx * 4);
    for (;;) {
        uint32_t r = CALL(Duel_GetVersion);
        int match;
        if ((int32_t)r > 1000) {
            match = (*param_2 == *p);
        } else {
            match = (((*p ^ *param_2) & 0xfff) == 0);
        }
        if (match)
            return CALL(Grave_RemoveAt, param_1, (uint32_t)idx);
        idx--;
        p--;
        if (idx < 0)
            return 0;
    }
}
