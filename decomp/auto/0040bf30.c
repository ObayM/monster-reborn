#include "../decomp.h"

// Updates two subsystem globals from a 16-bit flag and clears bit 14 of a status word
GAME_FN(0x40bf30, CDECLCALL, uint32_t, sub_40bf30, (void)) {
    uint32_t value = GAME_VAR(uint16_t, 0xa550a2);
    CALL_CDECL(0x413af0, value);
    CALL_CDECL(0x413b20);
    value = GAME_VAR(uint32_t, 0xa558ac);
    value &= 0xffffbfff;
    GAME_VAR(uint32_t, 0xa558ac) = value;
    return value;
}
