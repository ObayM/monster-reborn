#include "../decomp.h"

GAME_FN(0x5afc30, CDECLCALL, int32_t, Selection_FindKind, (uint32_t card)) {
    uint16_t target = (uint16_t)CALL(Card_FromKind, card);
    int32_t i = 0;
    if (GAME_VAR(uint16_t, Selection_Count) != 0) {
        for (;;) {
            if (CALL(Selection_IsTaken, (uint32_t)i) == 0) {
                if ((FIELD(uint32_t, (void *)Selection_Cards, i * 4) & 0xfff) == (uint32_t)target)
                    return i;
            }
            i++;
            if (!(i < (int32_t)(uint32_t)GAME_VAR(uint16_t, Selection_Count)))
                break;
        }
    }
    return -1;
}
