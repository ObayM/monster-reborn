#include "../decomp.h"

/* thin cdecl wrapper: runs the object at global 0x5f300c through method 0x41d050 and keeps the low byte */
GAME_FN(0x41cec0, CDECLCALL, uint8_t, sub_41cec0, (void)) {
    uint32_t r = CALL_THIS(0x41d050, GAME_VAR(uint32_t, 0x5f300c));
    return (uint8_t)(r & 0xff);
}
