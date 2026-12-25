#include "../decomp.h"

/* Sets up and starts the summon animation: it aims at the spot word given. */
GAME_FN(0x40ce70, CDECLCALL, uint32_t, CardAnim_Summon, (uint32_t packed, uint16_t *spot)) {
    uint16_t state = CardAnim_State;
    uint32_t kind = ((uint32_t)state & 0xff0bu) | 0x000au;
    uint32_t arg = packed & 0xffffu;
    CardAnim_Arg = arg;
    CardAnim_State = (uint16_t)kind;

    uint8_t low = (uint8_t)CardAnim_State;
    uint16_t from = *(volatile uint16_t *)spot;
    uint32_t going = (uint32_t)low & 0xfeu;
    GAME_VAR(uint16_t, ADDR(CardAnim_From)) = from;
    uint16_t to = *(volatile uint16_t *)spot;
    CardAnim_To = to;
    going |= 1u;
    CardAnim_State = (uint16_t)going;

    return ((uint32_t)(uintptr_t)spot & 0xffff0000u) | (uint32_t)to;
}
