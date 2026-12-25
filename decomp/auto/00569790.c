#include "../decomp.h"

/* whether this very card lies there face up and nothing stops its effect */
GAME_FN(0x569790, CDECLCALL, uint32_t, Place_HasActive, (uint32_t player, uint32_t place, uint32_t id)) {
    uint32_t card_addr = ADDR(Place_Card) + (player & 1) * 0xd44 + place * 0x90;
    uint32_t kind = CALL(Card_Kind, (uint32_t)(GAME_VAR(uint16_t, card_addr) & 0xfff));
    if ((kind & 0xffff) == id
        && (GAME_VAR(uint8_t, card_addr + 6) & 2) != 0
        && (GAME_VAR(uint8_t, card_addr + 0x8c) & 0x22) == 0) {
        uint32_t card = GAME_VAR(uint32_t, card_addr);
        uint32_t prohibited = CALL(Card_IsProhibited, card & 0xfff, ((card >> 12) & 1) + ((card >> 24) & 0x7f) * 2);
        if (prohibited == 0) {
            return 1;
        }
    }
    return 0;
}
