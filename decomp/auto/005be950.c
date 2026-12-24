#include "../decomp.h"

/* updates per-card bitfield state and appends the card index to a small list when linked */
GAME_FN(0x5be950, CDECLCALL, void, Card_UpdateState_5be950, (uint32_t param)) {
    uint32_t idx, cur, val;
    uint16_t count;
    uint16_t *state;
    uint16_t *list;

    CALL_CDECL(0x5be820, param);
    if (CALL_CDECL(0x5be1f0, param) == 0)
        return;

    count = GAME_VAR(uint16_t, 0xa54f3e);
    if (count >= 0xf)
        return;

    idx = param & 0xffff;
    state = (uint16_t *)&GAME_VAR(uint16_t, 0xa53ccc);
    cur = state[idx];
    val = (((cur & 0xfc00) + 0x400) ^ cur) & 0xc00;
    val ^= cur;
    state[idx] = (uint16_t)val;

    list = (uint16_t *)&GAME_VAR(uint16_t, 0xa54f00);
    list[count] = (uint16_t)param;
    GAME_VAR(uint16_t, 0xa54f3e) = (uint16_t)(count + 1);
}
