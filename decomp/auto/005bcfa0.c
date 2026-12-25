#include "../types/duel.h"

GAME_FN(0x5bcfa0, CDECLCALL, uint32_t, Question_MonsterType, (uint32_t player, uint32_t type)) {
    return CALL(Question_Ask, player, QUESTION_MONSTER_TYPE, type, 0);
}
