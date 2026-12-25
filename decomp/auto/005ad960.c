#include "../types/summon.h"

/* Starts the flip summon of the monster in the given place */
GAME_FN(0x5ad960, CDECLCALL, uint32_t, Summon_Flip, (uint32_t player, uint32_t place)) {
    uint32_t owner = player & 1;
    uint32_t old_target = Summon_Target;
    /* player, place, it came from the same place, face up and not in defense; tributes and their players stay */
    uint32_t target = (place & 0xff) | 0x100;
    target = (target << 5) | (place & 0x1f);
    target = (target << 1) | ((old_target & 0xf1ff4000u) ^ owner);
    Summon_How = HOW_NORMAL;
    Summon_Target = target;

    uint32_t card_addr = ADDR(Place_Card) + place * 0x90u + owner * 0xd44u;
    uint32_t card = *(uint32_t *)card_addr;
    uint32_t old_card = GAME_VAR(uint32_t, ADDR(Summon_Card));
    uint16_t word = *(uint16_t *)card_addr;
    GAME_VAR(uint32_t, ADDR(Summon_Card)) = (card & 0xfff) | (old_card & 0xffff0000u);

    uint16_t old_state = Summon_State;
    Summon_State = (uint16_t)((old_state & 0xffef) | 0xc);      /* kind = SUMMON_FLIP */
    if (CALL(Card_IsToon, (uint32_t)(word & 0xfff)) != 0)
        Summon_How = HOW_SPECIAL;
    return CALL(Summon_Start);
}
