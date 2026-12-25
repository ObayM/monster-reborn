#include "../types/duel.h"

/* marks the monster as attacked; Chthonian Emperor Dragon also loses its ready flag instead */
GAME_FN(0x56c180, CDECLCALL, void, Monster_MarkAttacked, (uint32_t player, int32_t slot)) {
    Place *place = PLACE_OF(player, slot);
    place->position_locked = 1;
    uint32_t id = place->card.id;
    if ((int16_t)CALL(Card_Kind, id) == KIND_CHTHONIAN_EMPEROR_DRAGON && place->ready) {
        place->ready = 0;
        return;
    }
    PLAYER_OF(player)->has_attacked |= 1u << (slot & 31);
}
