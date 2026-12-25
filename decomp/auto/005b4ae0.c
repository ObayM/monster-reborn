#include "../decomp.h"

/* compares two player-related counts selected by a flag in the object */
GAME_FN(0x5b4ae0, CDECLCALL, uint32_t, sub_5b4ae0, (uint8_t *param)) {
    uint32_t flag = *(uint8_t *)(param + 2) & 1;
    int32_t first = (int32_t)CALL(Field_CountSpells, 1 - flag, 0, 0, 1);
    int32_t second = (int32_t)CALL(Field_CountSpells, flag, 0, 0, 1);
    return (uint32_t)(first > second);
}
