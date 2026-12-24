#include "../decomp.h"

/* tests a card referenced by a 3-byte descriptor against the current selection */
GAME_FN(0x582860, CDECLCALL, uint32_t, Selection_TestCard_582860, (const uint8_t *desc)) {
    uint32_t cardIndex = *(const uint16_t *)desc;
    uint32_t cardId = CALL_CDECL(0x4022e0, cardIndex, 0);
    uint32_t flag = *(const uint8_t *)(desc + 2) & 1;
    uint32_t result = CALL_CDECL(0x599e30, flag, cardId, 0);
    return result != 0;
}
