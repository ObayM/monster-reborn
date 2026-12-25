#include "../decomp.h"

GAME_FN(0x574990, CDECLCALL, uint32_t, Place_LinkEquip, (uint32_t a, uint32_t b, uint32_t c)) {
    return CALL(Place_LinkCard, a, b, c, 1);
}
