#include "../types/duel.h"

/* Queues the standby effect of a face-up Jigen Bakudan, stepping the list cursor over the player's monster zones */

GAME_FN(0x5a7940, CDECLCALL, uint32_t, Standby_JigenBakudan, (uint32_t player)) {
    while ((Duel_ListState & 0x7f00) <= 0x400) {
        uint32_t place = (Duel_ListState >> 8) & 0x7f;
        uint32_t cardAddress = ADDR(Place_Card) + place * 0x90 + (player & 1) * 0xd44;
        uint32_t card = GAME_VAR(uint32_t, cardAddress) & 0xfff;
        if (CALL(Place_HasActive, player, place, KIND_JIGEN_BAKUDAN)) {
            uint32_t cardNow = GAME_VAR(uint32_t, cardAddress);     /* read again: the check may have moved it */
            uint32_t from = (((place & 0x1f) | (player << 15) | 0x20) << 16) | (card & 0xffff);
            uint32_t serial = ((cardNow >> 12) & 1) + ((cardNow >> 24) & 0x7f) * 2;
            CALL(Effect_Queue, from, serial, 0);
            uint32_t state = Duel_ListState;
            uint32_t step = (((state & 0xff00) + 0x100) ^ state) & 0x7f00;
            GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^= (uint16_t)step;
            return 0;
        }
        uint32_t state = Duel_ListState;
        uint32_t step = (((state & 0xff00) + 0x100) ^ state) & 0x7f00;
        GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^= (uint16_t)step;
    }
    return 1;
}
