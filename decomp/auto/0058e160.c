#include "../decomp.h"

/* checks an event trigger's conditions, sets the player flag and posts the event; the returned 16-bit value is always 0 */
GAME_FN(0x58e160, CDECLCALL, uint32_t, Event_Trigger, (uint8_t *base)) {
    uint32_t a = CALL(Effect_GetTarget, (uint32_t)base, 0);
    uint32_t lo = a & 0xff;
    uint32_t hi = (a >> 8) & 0xff;
    uint8_t *argslot = (uint8_t *)guest_frame() + 0xc; /* original spills lo over its stack argument */
    *(uint32_t *)argslot = lo;

    if (CALL(Effect_GetsPastBigShieldGardna, (uint32_t)base, lo, hi) == 0)
        return 0;

    uint32_t r1 = CALL(Player_ChangeFlag, (uint32_t)base[2] & 1, 0x12, 1);
    if (base[4] & 4)
        return r1 & 0xffff0000u;

    if (CALL(Effect_TargetIsThere, (uint32_t)base, 0, 0) == 0)
        return 0;

    uint32_t side = (uint32_t)base[2] & 1;
    uint32_t word = (uint32_t)base[0] | ((uint32_t)base[1] << 8);
    uint32_t arg3 = (hi << 8) | (uint32_t)argslot[0];
    uint32_t arg4 = (side << 8) | 3;
    uint32_t r2 = CALL(Event_AddLink, side, word, arg3, arg4);
    return r2 & 0xffff0000u;
}
