#include "../types/duel.h"

/* Harpie Lady and Cyber Harpie Lady count as one, and so on */
GAME_FN(0x5674e0, CDECLCALL, uint32_t, Card_SameName, (uint32_t a, uint32_t b)) {
    uint16_t first = (uint16_t)CALL(Card_Kind, a);
    uint16_t second = (uint16_t)CALL(Card_Kind, b);

    if (first >= KIND_BLUE_EYES_BABY_DRAGON) first = (uint16_t)(first - 2000);
    if (second >= KIND_BLUE_EYES_BABY_DRAGON) second = (uint16_t)(second - 2000);

    if (first == second) return 1;

    if (first == KIND_DARK_MAGICIAN || first == KIND_SKILLED_DARK_MAGICIAN)
        return (second == KIND_DARK_MAGICIAN || second == KIND_SKILLED_DARK_MAGICIAN) ? 1 : 0;
    if (first == KIND_KURIBOH || first == KIND_ARCANA_FORCE_XIV_THE_TEMPERANCE)
        return (second == KIND_KURIBOH || second == KIND_ARCANA_FORCE_XIV_THE_TEMPERANCE) ? 1 : 0;
    if (first == KIND_HARPIE_LADY || first == KIND_CYBER_HARPIE_LADY)
        return (second == KIND_HARPIE_LADY || second == KIND_CYBER_HARPIE_LADY) ? 1 : 0;
    if (first == KIND_POLYMERIZATION || first == KIND_SUPER_POLYMERIZATION)
        return (second == KIND_POLYMERIZATION || second == KIND_SUPER_POLYMERIZATION) ? 1 : 0;
    if (first == 0x4dd || first == KIND_SCAPEGOAT)
        return (second == 0x4dd || second == KIND_SCAPEGOAT) ? 1 : 0;

    return 0;
}
