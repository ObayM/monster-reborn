#include "../decomp.h"

GAME_FN(0x59ff90, CDECLCALL, uint32_t, EndPhase_FindSearchCard, (uint32_t unused, uint32_t flag, uint32_t id)) {
    uint8_t *entry = (uint8_t *)ADDR(EndPhase_SearchCards);
    for (int32_t i = 0; i < GAME_VAR(int32_t, ADDR(EndPhase_SearchCardCount)); i++, entry += 6) {
        if (id == (uint32_t)FIELD(uint16_t, entry, 2)) {
            uint32_t card = CALL(Card_FromKind, (uint32_t)FIELD(uint16_t, entry, 0));
            uint32_t key = (card & 0xffff) | (flag << 31) | 0x5f0000;
            if (CALL(Effect_CanQueue, key, 0, 0) != 0) {
                return key;
            }
        }
    }
    return 0;
}
