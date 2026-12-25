#include "../cards.h"

GAME_FN(0x581540, CDECLCALL, uint32_t, CanUse_FairysHandMirror, (uint8_t *card, uint8_t *other, uint32_t c)) {
    if (c || !other) return 0;
    if ((EFFECT_AT(other) & 0x3e) < 10 || (EFFECT_AT(other) & 0x3000) == 0x2000) return 0;
    if (!CALL(Effect_TargetsMonster, other)) return 0;
    if ((EFFECT_AT(other) >> 14 & 1 ^ OWNER(other)) != 1 - OWNER(card)) return 0;
    if (TYPE(EFFECT_ID(other)) != TYPE_SPELL) return 0;
    for (uint32_t player = 0; player < 2; player++) {
        for (uint32_t i = 0; i < 5; i++) {
            if (CALL(Place_CanBeTargeted, player, i) && CALL(Effect_CanRetarget, other, player, i)) return 1;
        }
    }
    return 0;
}
