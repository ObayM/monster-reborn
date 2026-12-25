#include "../decomp.h"

/* Kycoo of the other player forbids it */
GAME_FN(0x570bb0, CDECLCALL, uint32_t, Player_CanBanishGrave, (uint32_t a)) {
    int32_t r = (int32_t)CALL(Field_CountActive, 1u - a, 0x5e7u);
    return (r <= 0) ? 1u : 0u;
}
