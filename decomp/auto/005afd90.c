#include "../decomp.h"

GAME_FN(0x5afd90, CDECLCALL, int32_t, Selection_FindKindOf, (uint32_t param_1, uint32_t param_2)) {
    uint32_t id = CALL(Card_FromKind, param_2) & 0xffff;
    uint32_t count = (uint32_t)GAME_VAR(uint16_t, Selection_Count) & 0xffff;
    int32_t i = 0;

    if (count == 0)
        return -1;

    do {
        if (CALL(Selection_IsTaken, (uint32_t)i) == 0) {
            uint32_t v = GAME_VAR(uint32_t, Selection_Cards + (uint32_t)i * 4);
            if ((v & 0xfff) == id && ((v >> 0xc) & 1) == param_1)
                return i;
        }
        i++;
    } while (i < (int32_t)count);

    return -1;
}
