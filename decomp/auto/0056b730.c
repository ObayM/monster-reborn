#include "../decomp.h"

/* checks whether a card slot is eligible (non-empty, flag 2 set, flag 1 only if id is 0x31c, not masked) then calls 0x56b7d0 */
GAME_FN(0x56b730, CDECLCALL, uint32_t, sub_56b730_56b730, (uint32_t side, int32_t idx, uint32_t arg)) {
    uint32_t off = (side & 1) * 0xd44;
    uint32_t base = off + (uint32_t)idx * 0x90;
    uint32_t id = GAME_VAR(uint32_t, 0xa55d74 + base) & 0xfff;
    uint16_t flags;
    if (id == 0) {
        return 0;
    }
    flags = GAME_VAR(uint16_t, 0xa55d7a + base);
    if ((flags & 2) == 0) {
        return 0;
    }
    if (flags & 1) {
        uint32_t r = CALL_CDECL(0x4022e0, id);
        if ((uint16_t)r != 0x31c) {
            return 0;
        }
    }
    if (((1u << ((uint32_t)idx & 31)) & (uint32_t)GAME_VAR(uint16_t, 0xa55d70 + off)) != 0) {
        return 0;
    }
    return CALL_CDECL(0x56b7d0, side, idx, arg);
}
