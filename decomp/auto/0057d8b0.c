#include "../decomp.h"

/* conditionally looks up a card value and applies it to the card's state */
GAME_FN(0x57d8b0, CDECLCALL, uint32_t, sub_57d8b0, (uint16_t *card)) {
    uint32_t flags = card[1];
    if ((flags & 0x3000) == 0x1000) {
        uint32_t value = CALL_CDECL(0x57c450, flags & 1, (uint32_t)card[0]);
        CALL_CDECL(0x578460, (uint32_t)(card[1] & 1), value);
    }
    return 1;
}
