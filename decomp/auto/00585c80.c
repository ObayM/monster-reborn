#include "../types/duel.h"

/* Destroys the card this effect targets, unless Big Shield Gardna stops it */
GAME_FN(0x585c80, CDECLCALL, uint16_t, Run_DestroyTarget, (Effect *effect)) {
    uint32_t out = (uint32_t)effect;
    uint32_t player, place, id, v;

    if ((FIELD(uint8_t, effect, 0x4) & 4) != 0)
        return 0;
    if (CALL(Effect_TargetIsThere, effect, 0, (uint32_t)&out) == 0)
        return 0;
    player = out & 0xff;
    place = (out >> 8) & 0xff;
    if ((*(uint16_t *)(ADDR(Place_Card) + place * 0x90 + (player & 1) * 0xd44) & 0xfff) == 0)
        return 0;
    id = CALL(Card_Kind, (uint32_t)FIELD(uint16_t, effect, 0)) & 0xffff;
    if (id == KIND_TRIBUTE_TO_THE_DOOMED || id == KIND_THOUSAND_KNIVES) {
        if (CALL(Effect_GetsPastBigShieldGardna, effect, player, place) == 0)
            return 0;
    }
    v = CALL(Place_DestroyBy, effect, player, place);
    return v & 0xffff0000;
}
