#include "../decomp.h"

/* forgets how the card got where it is */
GAME_FN(0x5674a0, CDECLCALL, void, Card_ForgetHistory, (uint32_t *p)) {
    *p &= 0xff07bfff;
}
