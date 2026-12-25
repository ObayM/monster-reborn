#include "../decomp.h"

/* like DeckTable_SortList with a fixed range: 0xfffffffe first when flag is set, else 0xffffffff */
GAME_FN(0x4655d0, THISCALL, uint32_t, DeckTable_SortListSimple, (uint32_t self, uint32_t a, uint32_t b, uint32_t c, uint32_t flag))
{
    if ((uint8_t)flag != 0) {
        return CALL(DeckTable_SortList, self, a, b, c, 0xfffffffe, 0xffffffff, 0xffffffff, 0);
    }
    return CALL(DeckTable_SortList, self, a, b, c, 0xffffffff, 0xffffffff, 0xffffffff, 0);
}
