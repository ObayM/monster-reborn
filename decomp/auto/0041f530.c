#include "../decomp.h"

/* adds a chain number over a card and returns whether it worked */
GAME_FN(0x41f530, CDECLCALL, uint32_t, ChainMarks_AddLink, (uint32_t a, uint32_t b, uint32_t c)) {
    return CALL(ChainMarks_Add, ChainMarks_Instance, a, b, c) & 0xff;
}
