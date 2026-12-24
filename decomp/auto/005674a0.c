#include "../decomp.h"

/* clears several flag bits in a dword field */
GAME_FN(0x5674a0, CDECLCALL, void, MaskFlags_5674a0, (uint32_t *p)) {
    *p &= 0xff07bfff;
}
