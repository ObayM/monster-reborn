#include "../cards.h"
#include "../types/std.h"

/* Blows a card up, one step of the command at a time: look up its picture, start the explosion, wait, move the
 * card to the graveyard or out of the game, let others react, wait for the effects on screen. */
GAME_FN(0x405620, CDECLCALL, void, Command_BlowUpCard, (void)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t state = Command_State;
    uint32_t event = Event_Current;
    uint32_t player = (event & 0xffff) >> 15;
    uint32_t place = event >> 16;
    uint32_t banish = Event_Arg2 & 1;

    *(uint32_t *)(frame + 0x10) = place;

    switch (state & 0x7f) {
    case 0: {
        uint32_t view = CALL(CardViews_Get, player, place, 0);
        if (view != 0) {
            Event_CardId0 = FIELD(uint32_t, view, 0x10);
        } else {
            Event_CardId0 = 0;
        }
        NEXT_STEP();
        return;
    }
    case 1: {
        uint32_t flags = FIELD(uint8_t, PLACE_OF(player, place), offsetof(Place, flags));
        uint32_t old = *(uint32_t *)(frame + 0x10);
        *(uint16_t *)(frame + 0xc) = (player & 1) | (((flags << 8) | (place & 0xff)) << 6);
        /* the spot at 0xc is copied over the one at 0x10, a few bit fields at a time */
        uint32_t from = *(uint32_t *)(frame + 0xc);
        uint32_t spot = ((old ^ from) & 0x7ffe) ^ from;
        *(uint16_t *)(frame + 0x10) = spot;
        spot ^= (*(uint32_t *)(frame + 0x10) ^ from) & 0x4000;
        *(uint16_t *)(frame + 0x10) = spot;
        spot ^= (*(uint8_t *)(frame + 0x10) ^ from) & 0x3e;
        *(uint16_t *)(frame + 0x10) = spot;
        spot ^= (*(uint32_t *)(frame + 0x10) ^ from) & 0x3fc0;
        *(uint16_t *)(frame + 0x10) = spot;

        uint32_t pool = CALL(Mem_Alloc, 0xac);
        uint32_t edi1 = 0;
        if (pool != 0) {
            edi1 = CALL(ExplosionEffect_Construct, pool, Event_CardId0, frame + 0x10);
        }
        uint32_t vec = (uint32_t)DuelField_Instance;
        *(uint32_t *)(frame + 0x18) = 0;
        *(uint32_t *)(frame + 0x14) = ADDR(EffectRef_Vtable);
        *(uint32_t *)(frame + 0x20) = 0;
        *(uint32_t *)(frame + 0x1c) = 0;
        CALL_THIS(GAME_VAR(uint32_t, ADDR(EffectRef_Vtable) + 0x4), frame + 0x14);
        if (edi1 != 0) {
            *(uint32_t *)(frame + 0x18) = edi1;
            *(uint32_t *)(frame + 0x20) = (uint32_t)(frame + 0x14);
            *(uint32_t *)(frame + 0x1c) = (uint32_t)(frame + 0x14);
        }
        uint32_t pos = *(uint32_t *)(vec + 0x1330);
        CALL(Vector_InsertEffectRefs, vec + 0x1328, pos, 1, frame + 0x14);
        *(uint32_t *)(frame + 0x14) = ADDR(EffectRef_Vtable);
        CALL(SharedRef_Release, frame + 0x14);
        uint32_t v = Command_State;
        v = (v ^ (((v + 1) ^ v) & 0x7f)) & 0xffffc07f;
        Command_State = v;
        return;
    }
    case 2: {
        /* count up in bits 7 to 13 */
        uint32_t next = state ^ ((((state & ~0x7fu) + 0x80) ^ state) & 0x3f80);
        STATE = next;
        if ((next & 0x3f80) > 0x700) STATE = next ^ (((next + 1) ^ next) & 0x7f);
        return;
    }
    case 3: {
        CALL(Card_Copy, &Moving_Card, &PLACE_OF(player, place)->card);
        Card card;
        card.word = Moving_Card;
        uint32_t flags = FIELD(uint8_t, PLACE_OF(player, place), offsetof(Place, flags));
        *(uint16_t *)(frame + 0x10) = (player & 1) | ((flags << 8 | *(uint8_t *)(frame + 0x10)) << 6);
        *(uint16_t *)(frame + 0xc) = SPOT(card.owner, PLACE_GRAVE + banish, 1) | 0x8000;
        CALL(CardAnim_MoveToPlace, card.id, frame + 0x10, frame + 0xc);
        NEXT_STEP();
        return;
    }
    case 4: {
        uint32_t kind = CALL(Card_Kind, (state & 0xffff0000) | (uint16_t)Event_CardId0);
        CALL(Reaction_OnSummon, player, (uint16_t)kind);
        NEXT_STEP();
        return;
    }
    case 5: {
        uint8_t *field = (uint8_t *)DuelField_Instance;
        uint32_t ref = FIELD(uint32_t, field, 0x132c);
        if (ref == FIELD(uint32_t, field, 0x1330)) {
            STATE = state & ~0x4000u;
            return;
        }
        do {
            uint32_t effect = FIELD(uint32_t, ref, 4);
            if ((uint8_t)VCALL(effect, 4)) return;
            ref += 0x10;
        } while (ref != FIELD(uint32_t, field, 0x1330));
        END_COMMAND();
        return;
    }
    default:
        return;
    }
}
