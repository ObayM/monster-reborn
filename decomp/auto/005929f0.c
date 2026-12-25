#include "../types/duel.h"

GAME_FN(0x5929f0, CDECLCALL, uint32_t, Effect_PushPlace, (uint32_t effect, uint32_t player, uint32_t place)) {
    uint32_t card = PLACE_OF(player, place)->card.word;
    uint32_t target = (Card_Serial(card) << 8) | ((place & 0xf) << 4) | (player & 0xf);
    return CALL(Effect_PushTarget, effect, target);
}
