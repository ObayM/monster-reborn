#include "../decomp.h"

GAME_FN(0x569fc0, CDECLCALL, uint32_t, Zone_ShowBlocked, (void)) {
    uint32_t mask = 0;
    for (int32_t player = 0; player < 2; player++) {
        for (int32_t zone = 0; zone < 5; zone++) {
            if (CALL(Zone_IsUsable, player, zone) == 0)
                mask |= 1u << (player * 5 + zone);
        }
    }
    return CALL(FieldView_ShowBlocked, mask);
}
