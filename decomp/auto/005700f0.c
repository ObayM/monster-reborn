#include "../decomp.h"

GAME_FN(0x5700f0, CDECLCALL, uint32_t, Card_At, (uint32_t player, uint32_t zone, int32_t idx)) {
    uint32_t p = player & 1;
    switch (zone) {
    case 0xb:
        return Player_Hand + 4 * ((uint32_t)idx + 0x351 * p);
    case 0xc:
        return Player_Fusion + 4 * ((uint32_t)idx + 0x351 * p);
    case 0xd:
        return Player_Deck + 4 * ((uint32_t)idx + 0x351 * p);
    case 0xe:
        return Player_Grave + 4 * ((uint32_t)idx + 0x351 * p);
    case 0xf:
        return Player_Banished + 4 * ((uint32_t)idx + 0x351 * p);
    }
    int32_t sum = (int32_t)(zone + (uint32_t)idx);
    if (sum <= 0xa) {
        return Place_Card + (uint32_t)sum * 0x90 + 0x351 * p * 4;
    }
    uint32_t v = GAME_VAR(uint32_t, Battle_State) & 0xffff;
    if (player == (v & 1) && zone == ((v >> 8) & 7)) {
        return Battle_AttackerCard;
    }
    return Battle_TargetCard;
}
