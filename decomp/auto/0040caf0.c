#include "../decomp.h"

/* looks up an entry's low bits and may validate its flag via Card_IsFaceUp */
GAME_FN(0x40caf0, CDECLCALL, uint32_t, Selection_GetCardValidated, (uint32_t index)) {
    uint32_t flag = (&Selection_Cards)[index];
    flag = (flag >> 12) & 1u;

    if (((GAME_VAR(uint32_t, ADDR(Selection_Reason)) & 0xfffeu) == 8u) &&
        (flag == ((uint32_t)(uint8_t)(~Duel_Seats) & 1u))) {
        if (CALL(Card_IsFaceUp, flag, 0xfu, index) == 0) {
            return 0;
        }
    }

    return (&Selection_Cards)[index] & 0xfffu;
}
