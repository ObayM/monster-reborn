#include "../decomp.h"

/* clears one of two 0x90-byte slots for the selected entry */
GAME_FN(0x56a5c0, CDECLCALL, uint32_t, ClearSlot_56a5c0, (uint32_t param1, int32_t param2)) {
    uint32_t offset = (uint32_t)param2 * 0x90u + (param1 & 1u) * 0xd44u;
    return CALL_CDECL(0x5bddf0, (void *)(0x00a55d74u + offset), 0x90u);
}
