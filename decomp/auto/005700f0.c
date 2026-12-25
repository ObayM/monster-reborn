#include "../decomp.h"

GAME_FN(0x5700f0, CDECLCALL, uint32_t, Card_At, (uint32_t player, uint32_t zone, int32_t idx)) {
    uint32_t p = player & 1;
    switch (zone) {
    case 0xb:
        return ADDR(Player_Hand) + 4 * ((uint32_t)idx + 0x351 * p);
    case 0xc:
        return ADDR(Player_Fusion) + 4 * ((uint32_t)idx + 0x351 * p);
    case 0xd:
        return ADDR(Player_Deck) + 4 * ((uint32_t)idx + 0x351 * p);
    case 0xe:
        return ADDR(Player_Grave) + 4 * ((uint32_t)idx + 0x351 * p);
    case 0xf:
        return ADDR(Player_Banished) + 4 * ((uint32_t)idx + 0x351 * p);
    }
    int32_t sum = (int32_t)(zone + (uint32_t)idx);
    if (sum <= 0xa) {
        return ADDR(Place_Card) + (uint32_t)sum * 0x90 + 0x351 * p * 4;
    }
    uint32_t v = Battle_State & 0xffff;
    if (player == (v & 1) && zone == ((v >> 8) & 7)) {
        return ADDR(Battle_AttackerCard);
    }
    return ADDR(Battle_TargetCard);
}
