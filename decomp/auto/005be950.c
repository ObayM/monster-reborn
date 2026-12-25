#include "../decomp.h"

GAME_FN(0x5be950, CDECLCALL, void, SideDeck_AddCard, (uint32_t param)) {
    uint32_t idx, cur, val;
    uint16_t count;
    uint16_t *state;
    uint16_t *list;

    CALL(sub_5be820, param);
    if (CALL(Deck_HasRoomForCopy, param) == 0)
        return;

    count = GAME_VAR(uint16_t, Deck_SideCount);
    if (count >= 0xf)
        return;

    idx = param & 0xffff;
    state = (uint16_t *)&GAME_VAR(uint16_t, Trunk_Cards);
    cur = state[idx];
    val = (((cur & 0xfc00) + 0x400) ^ cur) & 0xc00;
    val ^= cur;
    state[idx] = (uint16_t)val;

    list = (uint16_t *)&GAME_VAR(uint16_t, Deck_Side);
    list[count] = (uint16_t)param;
    GAME_VAR(uint16_t, Deck_SideCount) = (uint16_t)(count + 1);
}
