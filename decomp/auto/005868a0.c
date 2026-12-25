#include "../types/events.h"

/* Acid Trap Hole: the target is turned face up and destroyed unless its defense is over 2000;
 * the flip effects of the Immortal of Thunder and of Spear Cretin still run */
GAME_FN(0x5868a0, CDECLCALL, uint16_t, Run_AcidTrapHole, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    uint32_t offset = place * 0x90 + (target & 1) * 0xd44;

    uint8_t step = Ask_RunStep;
    uint32_t card = (uint32_t)FIELD(uint16_t, (uint8_t *)ADDR(Place_Card), offset) & 0xfff;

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
        uint32_t kind;
        uint16_t place_flags;
        uint32_t card_word;
        uint32_t flags_byte;
        uint32_t serial;
        uint32_t defense_face;
        uint32_t how;
        uint32_t from;
        uint8_t flip[0x14];

        if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0)
            return 0;

        place_flags = FIELD(uint16_t, (uint8_t *)ADDR(Place_Card), offset + 6);
        if ((place_flags & 1u) == 0 || (place_flags & 2u) != 0)
            return 0;

        kind = CALL(Card_Kind, card) & 0xffff;
        if (kind != KIND_THE_IMMORTAL_OF_THUNDER && kind != KIND_SPEAR_CRETIN) {
            CALL(Place_TurnOverBy, effect, player, place, 1);
            return 0x7f;
        }

        CALL(Place_TurnOverBy, effect, player, place, 0);

        card_word = FIELD(uint32_t, (uint8_t *)ADDR(Place_Card), offset);
        flags_byte = FIELD(uint8_t, (uint8_t *)ADDR(Place_Card), offset + 6);
        serial = ((card_word >> 12) & 1u) + (((card_word >> 24) & 0x7fu) * 2u);
        defense_face = flags_byte & 3u;
        how = (((defense_face << 4) | (place & 0xfu)) << 1) | (player & 1u);
        from = (player & 1u) | ((place & 0x1fu) << 1);

        FIELD(uint16_t, flip, 0x00) = (uint16_t)card;
        FIELD(uint32_t, flip, 0x06) = 0;
        FIELD(uint32_t, flip, 0x0a) = 0;
        FIELD(uint32_t, flip, 0x0e) = 0;
        FIELD(uint32_t, flip, 0x02) = 0;
        FIELD(uint16_t, flip, 0x12) = 0;

        FIELD(uint16_t, flip, 0x02) = (uint16_t)from;
        FIELD(uint16_t, flip, 0x04) = (uint16_t)((serial << 5) & 0x1fe0u);
        FIELD(uint16_t, flip, 0x02) = (uint16_t)((FIELD(uint16_t, flip, 0x02) & 0xdfffu) | 0x1000u);
        FIELD(uint16_t, flip, 0x10) = (uint16_t)serial;
        FIELD(uint16_t, flip, 0x12) = (uint16_t)how;

        CALL(Event_ShowEffect, player, card, place);
        CALL(Effect_AskCost, flip, 0);
        CALL(Effect_AskTarget, flip, 0);
        CALL(Effect_Run, flip, 0);
        return 0x7f;
    }

    return 0;
}
