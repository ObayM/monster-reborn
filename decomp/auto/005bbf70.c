#include "../decomp.h"

GAME_FN(0x5bbf70, CDECLCALL, uint32_t, Player_HasExodia, (uint32_t a)) {
    if (CALL(Hand_CountKind, a, 0x10) == 0) return 0;
    if (CALL(Hand_CountKind, a, 0x11) == 0) return 0;
    if (CALL(Hand_CountKind, a, 0x12) == 0) return 0;
    if (CALL(Hand_CountKind, a, 0x13) == 0) return 0;
    return CALL(Hand_CountKind, a, 0x14) != 0;
}
