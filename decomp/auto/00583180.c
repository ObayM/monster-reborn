#include "../types/duel.h"

/* Works while a continuous or equip spell of either player lies on the table. */
GAME_FN(0x583180, CDECLCALL, int32_t, CanUse_CollectedPower, (uint32_t effect, uint32_t arg, uint32_t targets)) {
    if (targets == 0) {
        for (int32_t player = 0; player < 2; player++) {
            uint32_t spell = ADDR(SpellPlace_Card) + (uint32_t)(player & 1) * 3396;
            for (int32_t place = PLACE_SPELL; place < 10; place++) {
                uint32_t id = *(const uint32_t *)spell & 0xfff;
                if (CALL(Card_IsLasting, (uint32_t)player, (uint32_t)place, (int32_t)id) != 0) {
                    return 1;
                }
                spell += 0x90;
            }
        }
    }
    return 0;
}
