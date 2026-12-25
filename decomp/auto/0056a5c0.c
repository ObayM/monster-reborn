#include "../decomp.h"

GAME_FN(0x56a5c0, CDECLCALL, uint32_t, Place_Clear, (uint32_t param1, int32_t param2)) {
    uint32_t offset = (uint32_t)param2 * 0x90u + (param1 & 1u) * 0xd44u;
    return CALL(MemZero_5bddf0, (void *)(Place_Card + offset), 0x90u);
}
