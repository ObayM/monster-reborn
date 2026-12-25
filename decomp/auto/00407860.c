#include "../decomp.h"

/* calls 0x413ad0 with the 16-bit value at 0xa550a2, then clears bit 14 of the flags dword at Command_State */
GAME_FN(0x407860, CDECLCALL, void, sub_407860, (void)) {
    CALL_CDECL(AT_sub_413ad0, (uint32_t)GAME_VAR(uint16_t, 0xa550a2));
    GAME_VAR(uint32_t, Command_State) = GAME_VAR(uint32_t, Command_State) & 0xffffbfffu;
}
