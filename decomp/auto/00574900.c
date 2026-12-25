#include "../decomp.h"

GAME_FN(0x574900, CDECLCALL, void, Place_PostMarkDrop, (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4)) {
    if (CALL(Place_HasMark, p1, p2, p3) != 0) {
        uint32_t a = ((p2 & 0xff) << 8) | (p1 & 0xff);
        uint32_t b = ((uint32_t)(p4 == 0) << 8) | 3;
        uint32_t r = CALL(Card_FromKind, p3);
        uint32_t flags = (p1 != 0 ? 0x8000u : 0u) | 0x87;
        CALL(Event_Post, flags, r, a, b);
    }
}
