#include "../types/events.h"

/* Des Gardius: summons The Mask of Remnants from the deck and equips it to the effect's target */
GAME_FN(0x58eae0, CDECLCALL, uint32_t, Run_DesGardius, (Effect *effect)) {
    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint32_t state = Ask_RunStep;

    switch (state) {
    case 1: {
        uint32_t r = CALL(Event_Post, EVENT_OF(effect->player, EVENT_SHUFFLE_DECK), 1, 0, 0);
        return r & 0xffff0000u;
    }
    case 0x78: {
        uint32_t r = CALL(Deck_SendKindToGrave, effect->player, KIND_THE_MASK_OF_REMNANTS, 0, 0);
        return (r & 0xffff0000u) | 1u;
    }
    case 0x7d: {
        uint32_t r = CALL(Field_UpdateNegation);
        return (r & 0xffff0000u) | 1u;
    }
    case 0x7e: {
        uint32_t r = CALL(Place_LinkEquip, effect->player, TABLE_SPOT(effect->player, Ask_RunCount), target);
        return (r & 0xffff0000u) | 0x7du;
    }
    case 0x7f: {
        uint32_t zone = (uint8_t)CALL(Field_FindFreeSpellZone, effect->player);
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = Ask_RunStep | (zone << 8);
        uint32_t r = CALL(Deck_SummonKind, effect->player, KIND_THE_MASK_OF_REMNANTS, zone);
        return (r & 0xffff0000u) | 0x7eu;
    }
    case 0x80: {
        uint32_t r = CALL(Deck_CountKind, effect->player, KIND_THE_MASK_OF_REMNANTS);
        if (r != 0) {
            uint32_t id = CALL(Card_FromKind, KIND_THE_MASK_OF_REMNANTS);
            r = CALL(Field_HasRoomForSpell, effect->player, id);
            if (r != 0) {
                r = CALL(Effect_TargetIsThere, effect, 0, 0);
                if (r != 0) {
                    r = CALL(Target_Equip, effect, target);
                    if (r != 0)
                        return (r & 0xffff0000u) | 0x7fu;
                }
            }
        }
        return (r & 0xffff0000u) | 0x78u;
    }
    }
    return state == 0 ? 0xffff0000u : 0u;
}
