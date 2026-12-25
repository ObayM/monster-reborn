#include "../types/duel.h"

/* Kycoo of the other player forbids it */
GAME_FN(0x570bb0, CDECLCALL, uint32_t, Player_CanBanishGrave, (uint32_t player)) {
    return (int32_t)CALL(Field_CountActive, 1u - player, KIND_KYCOO_THE_GHOST_DESTROYER) <= 0;
}
