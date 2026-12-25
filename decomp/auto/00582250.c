#include "../decomp.h"

GAME_FN(0x582250, CDECLCALL, uint32_t, CanUse_DesGardius, (uint8_t *param)) {
    uint32_t r = CALL(Deck_CountKind, (uint32_t)(param[2] & 1), 0x4ea);
    return r != 0;
}
