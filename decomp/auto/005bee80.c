#include "../decomp.h"

/* if the flag in the global object is set, forwards three args to a thiscall method on the global at 0xa53754 */
GAME_FN(0x5bee80, CDECLCALL, void, sub_5bee80, (uint32_t a, uint32_t b, uint32_t c)) {
    if (FIELD(uint8_t, GAME_VAR(uint32_t, 0x5f2fb8), 0x1068) != 0) {
        CALL_THIS(0x5bf230, GAME_VAR(uint32_t, 0xa53754), a, b, c);
    }
}
