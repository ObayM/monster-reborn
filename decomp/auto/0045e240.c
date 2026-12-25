#include "../decomp.h"

GAME_FN(0x45e240, CDECLCALL, void, Hint_Set, (uint32_t value)) {
    GAME_VAR(uint32_t, 0x5ebee4) = value;
}
