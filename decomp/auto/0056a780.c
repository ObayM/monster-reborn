#include "../decomp.h"

/* whether one of this player's face-up monsters is a toon that Prohibition doesn't name */
GAME_FN(0x56a780, CDECLCALL, uint32_t, Field_HasActiveToon, (uint32_t player)) {
    uint8_t *monsters = (uint8_t *)(ADDR(Place_Card) + (player & 1u) * 0x0d44u);
    uint32_t place;

    for (place = 0; place < 5; place++, monsters += 0x90) {
        uint16_t id = (uint16_t)(*(uint16_t *)monsters & 0x0fffu);

        if (id != 0 && (monsters[6] & 2u) != 0) {
            if (CALL(Card_IsToon, id) != 0) {
                uint32_t word = *(uint32_t *)monsters;
                uint32_t serial = ((word >> 12) & 1u) + ((word >> 24) & 0x7fu) * 2u;

                if (CALL(Card_IsProhibited, id, serial) == 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
