#include "../cards.h"

/* returns 1 if the card is one of a specific set of kinds, else 0 */
GAME_FN(0x568310, CDECLCALL, uint32_t, Card_IsInSet, (uint32_t idx)) {
    uint32_t kind = KIND(idx);
    if (kind == KIND_LADY_PANTHER) return 1;
    if (kind > KIND_LADY_PANTHER) {
        switch (kind) {
        case KIND_CRIMSON_SENTRY:
        case KIND_EMPEROR_SEM:
        case KIND_THE_FORGIVING_MAIDEN:
        case KIND_FUSION_GATE:
            return 1;
        default:
            return 0;
        }
    }
    if (kind == KIND_LEVEL_UP || kind == KIND_RED_EYES_B_DRAGON || kind == KIND_ZOA) return 1;
    if (kind > KIND_LEVEL_UP) return kind == KIND_VALKYRION_THE_MAGNA_WARRIOR;
    return 0;
}
