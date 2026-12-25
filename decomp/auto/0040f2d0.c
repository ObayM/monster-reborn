#include "../decomp.h"

/* Which of the three games this is: Yugi, Kaiba or Joey. */
GAME_FN(0x40f2d0, CDECLCALL, uint32_t, Edition_Get, (void)) {
    return Edition_Current;
}
