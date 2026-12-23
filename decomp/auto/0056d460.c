#include "../decomp.h"

/* Fisher-Yates shuffles one block of 32-bit words for the slot selected by bit 0 of the argument;
   returns 0 if the player flag is set or the block count is too small, otherwise 1. */
GAME_FN(0x56d460, CDECLCALL, uint32_t, Player_ShuffleWords_56d460, (uint32_t param)) {
    if (CALL_CDECL(0x56d3c0, param) != 0)
        return 0;

    uint32_t idx = param & 1u;
    uint8_t count = (&GAME_VAR(uint8_t, 0xa55d68))[idx * 0xd44u];
    if (count < 2)
        return 0;

    uint32_t n = (uint32_t)count - 1u;
    if ((int32_t)n <= 0)
        return 1;

    uint32_t esi = idx * 0x351u;
    uint32_t *arr = &GAME_VAR(uint32_t, 0xa56434);
    uint32_t *iptr = &arr[esi + n];
    int32_t range = (int32_t)count;
    uint32_t counter = n;
    uint32_t tmp;

    do {
        int32_t r = (int32_t)CALL_CDECL(0x5bddb0, range);
        uint32_t *rptr = &arr[esi + (uint32_t)r];
        CALL_CDECL(0x5675c0, &tmp, rptr);
        CALL_CDECL(0x5675c0, rptr, iptr);
        CALL_CDECL(0x5675c0, iptr, &tmp);
        iptr -= 1;
        range -= 1;
        counter -= 1;
    } while (counter != 0);

    return 1;
}
