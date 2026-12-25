#include "../decomp.h"

/* scans the global card list for the first usable entry whose low 12 bits match the card's int ID */
GAME_FN(0x5afc30, CDECLCALL, int32_t, Card_FindByIntID, (uint32_t card)) {
    uint16_t target = (uint16_t)CALL(Card_GetIntID, card);
    int32_t i = 0;
    if (GAME_VAR(uint16_t, 0xa585a4) != 0) {
        for (;;) {
            if (CALL(sub_5afc10, (uint32_t)i) == 0) {
                if ((FIELD(uint32_t, (void *)0xa582a4, i * 4) & 0xfff) == (uint32_t)target)
                    return i;
            }
            i++;
            if (!(i < (int32_t)(uint32_t)GAME_VAR(uint16_t, 0xa585a4)))
                break;
        }
    }
    return -1;
}
