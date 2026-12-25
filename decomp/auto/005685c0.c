#include "../types/duel.h"

/* the Spirit Messages can never be played, and nothing can while Cold Wave's mark is on or Prohibition names it */
GAME_FN(0x5685c0, CDECLCALL, uint32_t, Card_IsUnplayable, (uint32_t card)) {
    uint16_t id = (uint16_t)CALL(Card_Kind, card);

    if (id >= KIND_SPIRIT_MESSAGE_I && id <= KIND_SPIRIT_MESSAGE_L) return 1;
    if (CALL(Player_HasMark, 0, KIND_COLD_WAVE) != 0) return 1;

    return CALL(Card_IsProhibited, card, 0xffffffff);
}
