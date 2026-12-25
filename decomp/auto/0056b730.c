#include "../types/duel.h"

/* face up, not attacked yet, and nothing on the table keeps it back */
GAME_FN(0x56b730, CDECLCALL, uint32_t, Monster_CanAttack, (uint32_t player, uint32_t place, uint32_t arg)) {
    Place *spot = PLACE_OF(player, place);
    uint32_t id = spot->card.id;
    if (id == 0) return 0;
    if (!spot->face_up) return 0;
    if (spot->defense && (uint16_t)CALL(Card_Kind, id) != KIND_TOTAL_DEFENSE_SHOGUN) return 0;
    if (PLAYER_OF(player)->has_attacked >> (place & 31) & 1) return 0;
    return CALL(Monster_MayAttack, player, place, arg);
}
