#include "../decomp.h"

GAME_FN(0x56f6d0, CDECLCALL, uint32_t, Monster_Race, (uint32_t a, uint32_t b)) {
    return CALL(sub_56f6f0, a, b, 0xffffffff);
}
