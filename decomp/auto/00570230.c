#include "../decomp.h"

GAME_FN(0x570230, CDECLCALL, uint32_t, Card_IdAt, (uint32_t param_1, uint32_t param_2, int32_t param_3)) {
    uint32_t p = param_1 & 1;
    uint32_t idx = (uint32_t)param_3 + p * 0x351;
    switch (param_2) {
    case 0xb: return ((uint32_t *)ADDR(Player_Hand))[idx] & 0xfff;
    case 0xc: return ((uint32_t *)ADDR(Player_Fusion))[idx] & 0xfff;
    case 0xd: return ((uint32_t *)ADDR(Player_Deck))[idx] & 0xfff;
    case 0xe: return ((uint32_t *)ADDR(Player_Grave))[idx] & 0xfff;
    case 0xf: return ((uint32_t *)ADDR(Player_Banished))[idx] & 0xfff;
    }
    int32_t s = (int32_t)(param_2 + (uint32_t)param_3);
    if (s < 0xb) {
        return ((uint32_t *)ADDR(Place_Card))[(uint32_t)s * 0x24 + p * 0x351] & 0xfff;
    }
    uint32_t v = Battle_State & 0xffff;
    uint32_t *ptr;
    if (param_1 != (v & 1) || param_2 != ((v >> 8) & 7)) {
        ptr = (uint32_t *)ADDR(Battle_TargetCard);
    } else {
        ptr = (uint32_t *)ADDR(Battle_AttackerCard);
    }
    return *ptr & 0xfff;
}
