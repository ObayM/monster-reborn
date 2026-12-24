#include "../decomp.h"

/* 5bcc70 with kind 0xe for the player whose turn it is */
GAME_FN(0x5bd030, CDECLCALL, uint32_t, PostE_5bd030, (uint32_t a))
{
    return CALL_CDECL(0x5bcc70, GAME_VAR(uint8_t, 0xa577fa) & 1, 0xe, a, 0);
}
