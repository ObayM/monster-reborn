#include "../cards.h"

/* Dragon Piper: the face-up cards of kind 0x148 in the spell zones are destroyed, and if any were,
 * every dragon lying face up in defense position turns around */
GAME_FN(0x583be0, CDECLCALL, uint16_t, Run_DragonPiper, (Effect *effect))
{
    if (effect->negated) return 0;
    switch (Ask_RunStep) {
    case 0x80: {
        uint32_t spell_zones = 0;
        for (uint32_t player = 0; player < 2; player++)
            for (uint32_t place = PLACE_SPELL; place < 10; place++)
                if (KIND(PLACE_OF(player, place)->card.id) == 0x148 && PLACE_OF(player, place)->face_up)
                    spell_zones |= 1u << (player * 16 + place);
        CALL(Field_DestroyBy, effect, spell_zones);
        return spell_zones ? 0x7f : 1;
    }
    case 0x7f:
        for (uint32_t player = 0; player < 2; player++)
            for (uint32_t place = 0; place < 5; place++)
                if (PLACE_OF(player, place)->card.id && PLACE_OF(player, place)->face_up && PLACE_OF(player, place)->defense
                    && (uint16_t)CALL(Monster_Race, player, place) == 1)   /* 1: dragon */
                    CALL(Effect_SwitchPosition, effect, player, place, 0, 0);
        return 1;
    }
    return 0;
}
