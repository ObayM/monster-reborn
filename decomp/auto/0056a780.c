#include "../decomp.h"

GAME_FN(0x56a780, CDECLCALL, uint32_t, Field_HasActiveToon, (uint32_t param)) {
    uint8_t *p = (uint8_t *)(ADDR(Place_Card) + (param & 1u) * 0x0d44u);
    uint32_t i;

    for (i = 0; i < 5; i++, p += 0x90) {
        uint16_t id = (uint16_t)(*(uint16_t *)p & 0x0fffu);

        if (id != 0 && (p[6] & 2u) != 0) {
            if (CALL(Card_IsToon, (uint32_t)id) != 0) {
                uint32_t dword = *(uint32_t *)p;
                uint32_t selector = ((dword >> 12) & 1u) + ((dword >> 24) & 0x7fu) * 2u;

                if (CALL(Card_IsProhibited, (uint32_t)id, selector) == 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
