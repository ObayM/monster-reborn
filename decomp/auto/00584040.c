#include "../types/events.h"

/* the slot descriptor this effect is given */
typedef struct {
    uint16_t card_id;   /* 0x00  which card the spot must hold */
    uint16_t spot;      /* 0x02  player in bit 0, place in bits 1 to 5 */
    uint8_t flags;      /* 0x04 */
} SlotEntry_584040;
_Static_assert(offsetof(SlotEntry_584040, spot) == 2, "spot");
_Static_assert(offsetof(SlotEntry_584040, flags) == 4, "flags");

/* Checks that the spot holds that card face up, marks its effect ready and links every face-up
 * Hitotsu-Me Giant on the table to it; always reports 0 in AX */
GAME_FN(0x584040, CDECLCALL, uint16_t, Run_CastleOfDarkIllusions, (SlotEntry_584040 *slot)) {
    if (slot->flags & 4)
        return 0;

    uint16_t spot = slot->spot;
    uint32_t spot_player = spot & 1u;
    uint32_t spot_place = (spot >> 1) & 0x1fu;
    Place *self = PLACE_OF(spot_player, spot_place);

    if (self->card.id != slot->card_id)
        return 0;
    if (!self->face_up)
        return 0;

    CALL(Event_Post, ((uint32_t)spot << 15) | EVENT_SET_EFFECT_READY, spot_place, 0, 0);

    uint32_t result = 0;
    for (uint32_t player = 0; player < 2; player++) {
        result = player;
        for (uint32_t place = 0; place < 5; place++) {
            Place *there = &PLAYERS[player].places[place];
            if (there->card.id != 0 && there->face_up) {
                result = CALL(Monster_Race, player, place);
                if ((uint16_t)result == KIND_HITOTSU_ME_GIANT) {
                    uint16_t giant_spot = slot->spot;
                    result = CALL(Event_AddLink, (uint32_t)giant_spot & 1u,
                                  TABLE_SPOT(giant_spot & 1u, (giant_spot >> 1) & 0x1fu),
                                  TABLE_SPOT(player, place), LINK_WHILE_OUT);
                }
            }
        }
    }
    return result & 0xffff0000u;
}
