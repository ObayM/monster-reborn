#include "../decomp.h"

GAME_FN(0x56a0d0, CDECLCALL, uint32_t, Place_CanTributeForSummon, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint16_t v = GAME_VAR(uint16_t, ADDR(Place_Card) + p3 * 0x90 + (p2 & 1) * 0xd44);
    uint32_t id = CALL(Card_Kind, (uint32_t)(v & 0xfff)) & 0xffff;
    if ((int32_t)id >= 0x781 && (int32_t)id <= 0x782) {
        return 0;
    }
    return CALL(Place_CanTribute, p1, p2, p3);
}
