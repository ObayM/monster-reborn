#include "../decomp.h"

/* 578460 with the amount 57c450 works out */
GAME_FN(0x57c5c0, CDECLCALL, uint32_t, Effect_57c5c0, (uint8_t *card))
{
    uint32_t r = CALL_CDECL(0x57c450, card[2] & 1, FIELD(uint16_t, card, 0));
    CALL_CDECL(0x578460, card[2] & 1, r);
    return 1;
}
