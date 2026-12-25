#include "../decomp.h"

GAME_FN(0x5be140, CDECLCALL, void, Language_Set, (int16_t language)) {
    Language_Current = language;
}
