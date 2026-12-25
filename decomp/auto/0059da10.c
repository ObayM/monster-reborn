#include "../decomp.h"

GAME_FN(0x59da10, CDECLCALL, void, Field_CountRapidFireMagician, (uint32_t param_1)) {
    uint32_t i;
    uint8_t *p = (uint8_t *)(ADDR(Place_Card) + (param_1 & 1) * 0xd44);
    for (i = 0; i < 5; i++, p += 0x90) {
        uint32_t word = FIELD(uint32_t, p, 0);
        uint32_t idx = word & 0xfff;
        if ((uint16_t)CALL(Card_Kind, idx) == 0x59a
            && (FIELD(uint8_t, p, 6) & 2) != 0) {
            uint32_t cnt = ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2;
            if (CALL(Card_IsProhibited, idx, cnt) == 0) {
                uint32_t ev = (param_1 != 0) ? 0x8088 : 0x88;
                CALL(Event_Post, ev, i, 1, 1);
            }
        }
    }
}
