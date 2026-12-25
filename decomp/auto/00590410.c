#include "../types/duel.h"

/* Vanity's Fiend: destroys the monsters its effect reaches */
GAME_FN(0x590410, CDECLCALL, uint16_t, Run_VanitysFiend, (Effect *effect)) {
    if (effect->negated) return 0;
    uint32_t places = 0;
    for (uint32_t n = 0; n < 2; n++) {
        uint32_t player = DUEL.phase.player ^ n;
        for (uint32_t place = 0; place < 5; place++)
            if (CALL(Target_VanitysFiend, effect, TABLE_SPOT(player, place)))
                places |= 1u << (player * 16 + place);
    }
    CALL(Field_DestroyBy, effect, places);
    return 0;
}
