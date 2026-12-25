#include "../decomp.h"

GAME_FN(0x59ce90, CDECLCALL, void, Field_CountMagicThorn, (int32_t side, uint32_t arg)) {
    uint32_t inv = 1 - (uint32_t)side;
    uint32_t *p = (uint32_t *)(ADDR(SpellPlace_State) + ((inv & 1) * 0x351) * 4);
    int32_t i;
    for (i = 5; i < 10; i++) {
        uint32_t id = CALL(Card_Kind, p[-0x23] & 0xfff);
        if ((uint16_t)id == 0x40e) {
            uint32_t v = p[0];
            uint8_t b = *(uint8_t *)((uint8_t *)p - 0x86);
            if (((b >> 1) & ~(v >> 5) & ~(v >> 1) & 1) != 0) {
                uint32_t flags = (inv != 0 ? 0x8000u : 0u) | 0x88u;
                CALL(Event_Post, flags, (uint32_t)i, arg, 1);
            }
        }
        p += 0x24;
    }
}
