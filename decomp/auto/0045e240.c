#include "../decomp.h"

GAME_FN(0x45e240, CDECLCALL, void, Hint_Set, (uint32_t value)) {
    Hint_Wanted = value;
}
