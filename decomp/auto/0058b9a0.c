#include "../types/duel.h"

GAME_FN(0x58b9a0, CDECLCALL, uint16_t, Run_ForcedRequisition, (Effect *effect))
{
    if (effect->negated) return 0;
    if (PLACE_OF(effect->player, effect->place)->card.id != effect->id) return 0;
    if (effect->part != 1) return 0;

    switch (Ask_RunStep) {
    case 0x7f: {
        uint32_t other = 1 - effect->player;
        uint32_t count = PLACE_OF(effect->player, effect->place)->value + 1;
        uint32_t hand_count = PLAYER_OF(other)->hand_count;
        if (count >= hand_count) count = hand_count;
        uint32_t result = CALL(Question_Discard, other, count, 0, 1);
        return result & 0xffff0000u;
    }
    case 0x80: {
        uint32_t result = CALL(Place_ChangeFlag, effect->player, effect->place, PLACE_FLAG_REQUISITIONED, 0);
        return (result & 0xffff0000u) | 0x7f;
    }
    default:
        return 0;
    }
}
