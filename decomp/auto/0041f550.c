#include "../decomp.h"

GAME_FN(0x41f550, CDECLCALL, uint32_t, sub_41f550, (uint32_t a, uint32_t b, uint32_t c)) {
    return CALL_THIS(0x41fea0, GAME_VAR(uint32_t, 0x5f3018), a, b, c);
}
