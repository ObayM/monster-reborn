#include "../decomp.h"
#include "../cards.h"

/* relays a chosen place as an event, then posts the reply it gets back as an effect */
GAME_FN(0x585310, CDECLCALL, uint64_t, Run_LegendaryKnights, (const uint8_t *effect)) {
    uint32_t spot = EFFECT_AT(effect);    /* the player in bit 0, the place in bits 1 to 5 */
    uint64_t reply = CALL64(Event_Post, (spot << 15) | 0x94, (spot >> 1) & 0x1f, 0, 0);
    uint32_t message = ((uint32_t)(reply >> 32) & 0xffff0000u) | ((spot & 1) << 15) | 0x3a;
    return CALL64(Event_Post, message, 0, 0, 0) & 0xffffffffffff0000ULL;
}
