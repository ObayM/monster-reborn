#include "../decomp.h"

GAME_FN(0x444210, CDECLCALL, uint32_t, sub_444210, (void)) {
    return *(uint8_t *)(GAME_VAR(uint32_t, 0x5f3234) + 0x41);
}
