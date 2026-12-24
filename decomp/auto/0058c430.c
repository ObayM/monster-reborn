#include "../decomp.h"

/* checks a card's flag bit and low 12-bit id against the suit/rank table, dispatching an event on match */
GAME_FN(0x58c430, CDECLCALL, uint32_t, Card_ValidateAndDispatch_58c430, (uint8_t *card)) {
    if ((FIELD(uint8_t, card, 4) & 4) == 0) {
        uint16_t w = FIELD(uint16_t, card, 2);
        uint32_t suit = w & 1u;
        uint32_t rank = (w >> 1) & 0x1fu;
        uint32_t entry = *(const uint32_t *)(0x00a55d74u + 144u * rank + 3396u * suit);
        if ((uint16_t)(entry & 0xfffu) == FIELD(uint16_t, card, 0)) {
            CALL_CDECL(0x59d370, suit, rank);
        }
    }
    return 0;
}
