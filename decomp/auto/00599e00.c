#include "../decomp.h"

GAME_FN(0x599e00, CDECLCALL, uint32_t, Grave_CanRevive, (uint32_t param_1, uint32_t param_2)) {
    uint32_t addr = ADDR(Player_Grave) + 4u * (param_2 + (param_1 & 1u) * 0x351u);
    return CALL(Card_CanBeRevived, addr);
}
