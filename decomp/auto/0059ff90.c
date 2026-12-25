#include "../decomp.h"

GAME_FN(0x59ff90, CDECLCALL, uint32_t, EndPhase_FindSearchCard, (uint32_t unused, uint32_t flag, uint32_t id)) {
    int32_t i = 0;
    uint8_t *p = (uint8_t *)ADDR(EndPhase_SearchCards);
    while (i < GAME_VAR(int32_t, ADDR(EndPhase_SearchCardCount))) {
        if (id == (uint32_t)FIELD(uint16_t, p, 2)) {
            uint32_t r = CALL(Card_FromKind, (uint32_t)FIELD(uint16_t, p, 0));
            uint32_t key = (r & 0xffff) | (flag << 31) | 0x5f0000;
            if (CALL(Effect_CanQueue, key, 0, 0) != 0) {
                return key;
            }
        }
        i++;
        p += 6;
    }
    return 0;
}
