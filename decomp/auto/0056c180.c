#include "../decomp.h"

/* marks a card slot as flagged (0x20000) and sets a per-slot bit in the side's mask, or clears bit 0x200 if its id is 0x538 */
GAME_FN(0x56c180, CDECLCALL, void, Card_MarkSlot_56c180, (uint32_t side, int32_t slot)) {
    uint32_t p = side & 1;
    uint32_t sideOff = p * 0xd44;
    uint32_t off = (uint32_t)slot * 0x90 + sideOff;
    uint32_t id;

    GAME_VAR(uint32_t, 0xa55e00 + off) |= 0x20000;
    id = GAME_VAR(uint16_t, 0xa55d74 + off) & 0xfff;
    if ((int16_t)CALL_CDECL(0x4022e0, id) == 0x538 && (GAME_VAR(uint16_t, 0xa55d7a + off) & 0x200) != 0) {
        GAME_VAR(uint16_t, 0xa55d7a + off) = (uint16_t)(GAME_VAR(uint16_t, 0xa55d7a + off) & 0xfdff);
        return;
    }
    GAME_VAR(uint16_t, 0xa55d70 + sideOff) |= (uint16_t)(1u << ((uint32_t)slot & 31));
}
