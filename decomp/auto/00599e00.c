#include "../types/duel.h"

GAME_FN(0x599e00, CDECLCALL, uint32_t, Grave_CanRevive, (uint32_t player, uint32_t index)) {
    return CALL(Card_CanBeRevived, &PLAYER_OF(player)->grave[index]);
}
