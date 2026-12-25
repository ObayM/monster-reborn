#include "../types/events.h"

/* Acid Trap Hole: the target is turned face up and destroyed unless its defense is over 2000;
 * the flip effects of the Immortal of Thunder and of Spear Cretin still run */
GAME_FN(0x5868a0, CDECLCALL, uint16_t, Run_AcidTrapHole, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    uint32_t offset = place * sizeof(Place) + (target & 1) * sizeof(Player);    /* of that place in the table */

    uint8_t step = Ask_RunStep;
    uint32_t card = GAME_VAR(uint16_t, ADDR(Place_Card) + offset) & 0xfff;

    if (step == 0x7e) {
        if ((int32_t)CALL(Monster_Defense, player, place) > 2000)
            CALL(Place_TurnOverBy, effect, player, place, 0);
        else
            CALL(Place_DestroyBy, effect, player, place);
        return 1;
    }

    if (step == 0x7f) {
        CALL(Event_ShowFlip, player, card);
        CALL(Event_Post, EVENT_OF(player, EVENT_WAIT), 0xf, 0, 0);
        CALL(Field_RunCastleOfDarkIllusions, 0xffffffff);
        return 0x7e;
    }

    if (step == 0x80) {
        Effect flip;    /* the flip effect of the turned card */

        if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0)
            return 0;

        /* it has to be a face-down monster in defense position */
        uint16_t flags = GAME_VAR(uint16_t, ADDR(Place_Flags) + offset);
        if ((flags & 1) == 0 || (flags & 2) != 0)
            return 0;

        uint32_t kind = CALL(Card_Kind, card) & 0xffff;
        if (kind != KIND_THE_IMMORTAL_OF_THUNDER && kind != KIND_SPEAR_CRETIN) {
            CALL(Place_TurnOverBy, effect, player, place, 1);
            return 0x7f;
        }

        CALL(Place_TurnOverBy, effect, player, place, 0);

        uint32_t word = GAME_VAR(uint32_t, ADDR(Place_Card) + offset);
        uint32_t position = GAME_VAR(uint8_t, ADDR(Place_Flags) + offset) & 3;
        uint32_t serial = Card_Serial(word);
        uint32_t about = ((position << 4 | (place & 0xf)) << 1) | (player & 1);
        uint32_t from = (player & 1) | ((place & 0x1f) << 1);

        flip.id = card;
        FIELD(uint32_t, &flip, 0x06) = 0;
        FIELD(uint32_t, &flip, 0x0a) = 0;
        FIELD(uint32_t, &flip, 0x0e) = 0;
        FIELD(uint32_t, &flip, 0x02) = 0;
        FIELD(uint16_t, &flip, 0x12) = 0;

        flip.from = from;
        flip.flags = (serial << 5) & 0x1fe0;
        flip.from = (flip.from & 0xdfff) | 0x1000;      /* its lasting effect */
        FIELD(uint16_t, &flip, 0x10) = serial;
        FIELD(uint16_t, &flip, 0x12) = about;

        CALL(Event_ShowEffect, player, card, place);
        CALL(Effect_AskCost, &flip, 0);
        CALL(Effect_AskTarget, &flip, 0);
        CALL(Effect_Run, &flip, 0);
        return 0x7f;
    }

    return 0;
}
