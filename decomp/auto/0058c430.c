#include "../decomp.h"

GAME_FN(0x58c430, CDECLCALL, uint16_t, Run_Prohibition, (uint8_t *card)) {
    if ((FIELD(uint8_t, card, 4) & 4) == 0) {
        uint16_t w = FIELD(uint16_t, card, 2);
        uint32_t suit = w & 1u;
        uint32_t rank = (w >> 1) & 0x1fu;
        uint32_t entry = *(const uint32_t *)(ADDR(Place_Card) + 144u * rank + 3396u * suit);
        if ((uint16_t)(entry & 0xfffu) == FIELD(uint16_t, card, 0)) {
            CALL(Field_RunProhibition, suit, rank);
        }
    }
    return 0;
}
