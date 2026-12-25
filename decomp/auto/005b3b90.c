#include "../types/duel.h"

/* the chain responses at the end of the table are tried first, then the trigger responses */
GAME_FN(0x5b3b90, CDECLCALL, uint32_t, Cpu_PickChain, (uint32_t player, uint16_t *card)) {
    uint16_t bits = card[1];
    if ((((bits >> 14) & 1) ^ (bits & 1)) == player) {
        if (CALL(Card_IsMonster, card[0]) == 0) {
            if ((uint16_t)CALL(Card_Kind, card[0]) != KIND_FAIRY_BOX) {
                return 0;
            }
        }
    }
    for (uint32_t entry = ADDR(Cpu_ChainResponses); entry < ADDR(Cpu_PlayFirst); entry += 8) {
        if (CALL(Cpu_TryResponse, player, entry, card) != 0) {
            return 1;
        }
    }
    for (uint32_t entry = ADDR(Cpu_Responses); entry < ADDR(Cpu_ChainResponses); entry += 8) {
        if (CALL(Cpu_TryResponse, player, entry, card) != 0) {
            return 1;
        }
    }
    return 0;
}
