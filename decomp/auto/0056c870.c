#include "../decomp.h"

/* scans the per-slot table (selected by param_1 & 1) for an entry matching *param_2, returning a lookup result */
GAME_FN(0x56c870, CDECLCALL, uint32_t, sub_56c870, (uint32_t param_1, const uint32_t *param_2)) {
    uint32_t sel = param_1 & 1;
    int32_t idx = (int32_t)*(const uint8_t *)(Player_GraveCount + sel * 0xd44) - 1;
    uint32_t *p;
    if (idx < 0)
        return 0;
    p = (uint32_t *)(Player_Grave + sel * 0xd44 + (uint32_t)idx * 4);
    for (;;) {
        uint32_t r = CALL(Duel_GetVersion);
        int match;
        if ((int32_t)r > 1000) {
            match = (*param_2 == *p);
        } else {
            match = (((*p ^ *param_2) & 0xfff) == 0);
        }
        if (match)
            return CALL(Bank_RemoveIndex, param_1, (uint32_t)idx);
        idx--;
        p--;
        if (idx < 0)
            return 0;
    }
}
