#include "../types/duel.h"

/* Shield & Sword: marks every face up monster so its attack and defense are swapped */
GAME_FN(0x5881d0, CDECLCALL, uint16_t, Run_ShieldAndSword, (Effect *effect))
{
    if (effect->negated)
        return 0;

    uint8_t *frame = (uint8_t *)guest_frame();
    /* original's [esp+0x14] after pushing edi, ebx, ebp, esi is 0x8 past the
       post-prologue (push edi) esp */
    uint32_t *slot = (uint32_t *)(frame + 0x8);
    *slot = 0;

    uint32_t result = 0;
    for (uint32_t player = 0; player < 2; player++) {
        result = 0;
        for (uint32_t place = 0; place < 5; place++) {
            Place *spot = PLACE_OF(player, place);
            if (spot->card.id != 0 && spot->face_up)
                result = CALL(Place_AddLinkFrom, effect->player, effect->id,
                              TABLE_SPOT(player, place), LINK_STATS_MARK);
        }
        *slot = player + 1;
    }
    return result & 0xffff0000;
}
