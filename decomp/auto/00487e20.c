#include "../decomp.h"

/* clears byte at +4 of each object referenced by a list of 16-byte entries */
GAME_FN(0x487e20, THISCALL, void, PlaceMarks_HideAll, (uint8_t *self)) {
    uint32_t it = FIELD(uint32_t, self, 0x08);
    uint32_t end = FIELD(uint32_t, self, 0x0c);
    if (it != end) {
        do {
            uint8_t *obj = (uint8_t *)FIELD(uint32_t, (uint8_t *)it, 0x04);
            it += 0x10;
            FIELD(uint8_t, obj, 0x04) = 0;
            end = FIELD(uint32_t, self, 0x0c);
        } while (it != end);
    }
}
