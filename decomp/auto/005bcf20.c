#include "../types/duel.h"

GAME_FN(0x5bcf20, CDECLCALL, uint32_t, Question_ViewOpponentsDeck, (uint32_t player)) {
    return CALL(Question_Ask, player, QUESTION_VIEW_OPPONENTS_DECK, 0, 0);
}
