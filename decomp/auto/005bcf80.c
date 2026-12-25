#include "../types/duel.h"

/* asks which of two attributes a card should get, both packed into one word */
GAME_FN(0x5bcf80, CDECLCALL, uint32_t, Question_Attribute, (uint32_t player, uint32_t first, uint32_t second)) {
    uint32_t both = (first & 0xff) | (second & 0xff) << 8;
    return CALL(Question_Ask, player, QUESTION_ATTRIBUTE, both, 0);
}
