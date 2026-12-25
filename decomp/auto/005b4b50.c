#include "../decomp.h"

/* looks up a per-class table byte (table selected by bit 0 of field at +2) and reports whether it is >= 5 */
GAME_FN(0x5b4b50, CDECLCALL, uint32_t, sub_5b4b50, (uint32_t obj)) {
    uint32_t bit = FIELD(uint8_t, obj, 2) & 1u;
    uint32_t sel = (0xffffffffu - bit) & 1u;
    uint8_t v = FIELD(uint8_t, (uint8_t *)Player_GraveCount, sel * 0xd44u);
    return (v >= 5u) ? 1u : 0u;
}
