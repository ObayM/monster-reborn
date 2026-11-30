#include "../decomp.h"

/* sets a bit-flag state for index; if the current bit differs from the requested value, apply it and notify */
GAME_FN(0x5798f0, CDECLCALL, void, sub_5798f0_5798f0, (uint32_t idx, uint32_t val)) {
    if (((GAME_VAR(uint32_t, 0xa577ec) >> (idx & 31)) & 1) != val) {
        CALL_CDECL(0x570670, idx, val);
        CALL_CDECL(0x5b9170, 0xc, idx, val, 0);
    }
}
