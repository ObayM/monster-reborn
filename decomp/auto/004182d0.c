#include "../decomp.h"

/* sets a boolean flag byte */
GAME_FN(0x4182d0, CDECLCALL, void, SetFlag_4182d0, (void)) {
    GAME_VAR(uint8_t, 0x5f2fe0) = 1;
}
