#include "../cards.h"

/* Dragon Capture Jar: turns every face-up dragon on the field into defense position */
GAME_FN(0x5849d0, CDECLCALL, uint16_t, Run_DragonCaptureJar, (Effect *effect)) {
    uint32_t from = effect->from;
    if (effect->negated
        || (GAME_VAR(uint32_t, ADDR(Place_Card) + (from & 1) * 0xd44 + (from >> 1 & 0x1f) * 0x90) & 0xfff) != effect->id)
        return 0;
    for (uint32_t player = 0; player < 2; player++)
        for (uint32_t place = 0; place < 5; place++) {
            uint8_t *there = (uint8_t *)(ADDR(Place_Card) + player * 0xd44 + place * 0x90);
            if ((there[6] & 3) == 2 && FIELD(uint32_t, there, 0) & 0xfff && (uint16_t)CALL(Monster_Race, player, place) == 1)
                CALL(Effect_SwitchPosition, effect, player, place, 0, 0);
        }
    return 0;
}
