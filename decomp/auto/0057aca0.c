#include "../decomp.h"

/* checks whether a card can be used/played in the duel */
GAME_FN(0x57aca0, CDECLCALL, int32_t, Duel_CheckCardEligible, (uint8_t *card, uint32_t param)) {
    uint32_t hi = (param >> 8) & 0xff;
    uint32_t lo = param & 0xff;
    uint32_t flag = card[2] & 1;

    if (CALL(Place_CanTribute, flag, lo, hi) == 0)
        return 0;

    if ((uint32_t)(card[2] & 1) != lo) {
        uint32_t addr = Place_Flags + hi * 0x90 + (lo & 1) * 0xd44;
        if ((*(uint8_t *)addr & 2) == 0)
            return 0;
    }

    uint8_t *out = (uint8_t *)guest_frame() + 0xc;
    CALL(Monster_CalcStats, lo, hi, (uint32_t)out);

    if (*(int32_t *)(out + 4) <= 1000 && out[3] == 0x02)
        return 1;
    return 0;
}
