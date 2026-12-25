#include "../cards.h"

/* Dragon Piper: the face-up cards of kind 0x148 in the spell zones are destroyed, and if any were,
 * every dragon lying face up in defense position turns around */
GAME_FN(0x583be0, CDECLCALL, uint16_t, Run_DragonPiper, (uint8_t *card))
{
    if (card[4] & 4) return 0;      /* the effect is negated */
    switch (Ask_RunStep) {
    case 0x80: {
        uint32_t places = 0;
        for (uint32_t player = 0; player < 2; player++)
            for (uint32_t place = 5; place < 10; place++)
                if (KIND(ID(PLACE(player, place))) == 0x148 && PLACE(player, place)[6] & 2)
                    places |= 1u << (player * 16 + place);
        CALL(Field_DestroyBy, card, places);
        return places ? 0x7f : 1;
    }
    case 0x7f:
        for (uint32_t player = 0; player < 2; player++)
            for (uint32_t place = 0; place < 5; place++)
                if (ID(PLACE(player, place)) && (PLACE(player, place)[6] & 3) == 3 && (uint16_t)CALL(Monster_Race, player, place) == 1)
                    CALL(Effect_SwitchPosition, card, player, place, 0, 0);
        return 1;
    }
    return 0;
}
