#include "../decomp.h"

GAME_FN(0x56c180, CDECLCALL, void, Monster_MarkAttacked, (uint32_t side, int32_t slot)) {
    uint32_t p = side & 1;
    uint32_t sideOff = p * 0xd44;
    uint32_t off = (uint32_t)slot * 0x90 + sideOff;
    uint32_t id;

    GAME_VAR(uint32_t, ADDR(Place_State) + off) |= 0x20000;
    id = GAME_VAR(uint16_t, ADDR(Place_Card) + off) & 0xfff;
    if ((int16_t)CALL(Card_Kind, id) == 0x538 && (GAME_VAR(uint16_t, ADDR(Place_Flags) + off) & 0x200) != 0) {
        GAME_VAR(uint16_t, ADDR(Place_Flags) + off) = (uint16_t)(GAME_VAR(uint16_t, ADDR(Place_Flags) + off) & 0xfdff);
        return;
    }
    GAME_VAR(uint16_t, ADDR(Player_Attacked) + sideOff) |= (uint16_t)(1u << ((uint32_t)slot & 31));
}
