#include "../types/duel.h"

/* Only some cards discard as a cost, and they ask for different numbers of cards */
GAME_FN(0x57d7c0, CDECLCALL, uint32_t, Cost_Discard, (Effect *effect)) {
    uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;
    if ((uint32_t)(kind - 0x3ff) > 0x31) {
        return 1;
    }
    uint32_t count;
    switch (kind) {
    case KIND_TRIBUTE_TO_THE_DOOMED:
    case KIND_MAGIC_JAMMER:
        count = 1;
        break;
    case KIND_FINAL_DESTINY:
        count = 5;
        break;
    case KIND_DARKNESS_APPROACHES:
        count = 2;
        break;
    default:
        return 1;
    }
    CALL(Question_DiscardCost, (uint32_t)(FIELD(uint8_t, effect, 2) & 1), count, 0, 0);
    return 1;
}
