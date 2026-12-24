#include "../decomp.h"

GAME_FN(0x57c660, CDECLCALL, uint32_t, sub_57c660_57c660, (uint32_t ptr)) {
    uint32_t v = (uint32_t)(*(uint8_t *)(ptr + 2)) & 1;
    CALL_CDECL(0x5bcf00, v, 0xffff, 1);
    return 1;
}
