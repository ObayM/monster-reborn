#include "../types/anim.h"
#include "../cards.h"
#include "../types/duel_field.h"

/* what the command keeps on the stack */
typedef struct ShowEffectFrame {
    uint8_t unused[0x12];
    uint16_t spot;
    uint32_t card;
    int32_t last_place;
    int32_t first_place;
    uint32_t made;          
    int32_t side;           
    uint32_t both_sides;    
    int32_t player;             /* whose card is played */
    SharedRef ref;
} ShowEffectFrame;

/* puts an activation effect over a card view and counts it */
static void add_activation(ShowEffectFrame *frame, uint32_t view, uint32_t card)
{
    uint32_t effect = CALL(Mem_Alloc, 0x12c);
    if (effect) {
        uint32_t spot = CALL(CardView_GetSpot, view, &frame->spot);
        effect = CALL(ActivateEffect_Construct, effect, card, spot);
    }

    DuelField *field = DuelField_Instance;
    CALL(SharedRef_InitEffect, &frame->ref, 0, 0);
    VCALL(&frame->ref, 4);
    if (effect) {
        frame->ref.obj = (void *)(uintptr_t)effect;
        frame->ref.prev = &frame->ref;
        frame->ref.next = &frame->ref;
    }
    CALL(Vector_InsertEffectRef, &field->overlays, field->overlays.last, &frame->ref);
    CALL(SharedRef_DestructEffect, &frame->ref);
    frame->made++;
}

/* shows a card's effect being played: it waits for the effect views already on the screen, then gives every
 * matching card on the table an activation view, or shows the card's picture on its own when none matches */
GAME_FN(0x40aa40, CDECLCALL, uint32_t, Command_ShowCardEffect, (void)) {
    ShowEffectFrame *frame = (ShowEffectFrame *)(uintptr_t)guest_frame();
    uint32_t event = Event_Current;
    uint32_t player = (event & 0x8000) >> 15;
    frame->player = player;

    uint32_t id = CALL(Card_FromKind, event >> 16) & 0xffff;

    frame->both_sides = Event_Arg2 & 0xffff;
    frame->card = id;

    uint32_t state = STEP;

    if (state == 0) {
        if (CALL(Card_IsMonster, id)) {
            uint32_t kind = CALL(Card_Kind, id) & 0xffff;
            CALL(Reaction_OnCardPlayed, player, kind);
        }
        return NEXT_STEP();
    }

    if (state == 1) {
        DuelField *field = DuelField_Instance;
        for (SharedRef *ref = (SharedRef *)field->overlays.first; ref != (SharedRef *)field->overlays.last; ref++) {
            uint32_t busy = VCALL(ref->obj, EFFECT_IS_BUSY);
            if ((uint8_t)busy) return busy;
        }

        frame->made = 0;
        if (CALL(Card_IsMonster, id)) {
            frame->first_place = PLACE_MONSTER;
            frame->last_place = 4;
        } else {
            frame->first_place = PLACE_SPELL;
            frame->last_place = PLACE_FIELD;
        }

        frame->side = 0;
        for (;;) {
            int32_t side = frame->side;
            uint32_t arg = frame->both_sides;
            uint32_t side_player = frame->player;

            if (arg != 0 || side == (int32_t)side_player) {
                int32_t first = frame->first_place;
                int32_t last = frame->last_place;

                if (first <= last) {
                    Place *place = PLACE_OF(side, first);
                    int32_t at = first;
                    do {
                        if (place->card.id == id) {
                            if (place->face_up & ~place->negated & ~place->in_use & 1) {
                                uint32_t view = CALL(CardViews_Get, side, at, 0);
                                if (view) add_activation(frame, view, id);
                            }
                        }
                        at++;
                        place++;
                    } while (at <= frame->last_place);
                }
            }

            if (++frame->side >= 2) break;
        }

        if (!frame->made) {
            uint32_t effect = CALL(Mem_Alloc, 0x134);
            if (effect) effect = CALL(ShowCardEffect_Construct, effect, id);

            DuelField *field = DuelField_Instance;
            frame->ref.obj = NULL;
            frame->ref.prev = NULL;
            frame->ref.next = NULL;
            frame->ref.vtbl = ADDR(EffectRef_Vtable);
            CALL(SharedRef_Set, &frame->ref, effect);
            CALL(Vector_InsertEffectRef, &field->overlays, field->overlays.last, &frame->ref);
            CALL(SharedRef_DestructEffect, &frame->ref);
        }

        VCALL(DuelField_Instance->card_panel, 0x24, id);
        return NEXT_STEP();
    }

    if (state == 2) {
        DuelField *field = DuelField_Instance;
        for (SharedRef *ref = (SharedRef *)field->overlays.first; ref != (SharedRef *)field->overlays.last; ref++) {
            uint32_t busy = VCALL(ref->obj, EFFECT_IS_BUSY);
            if ((uint8_t)busy) return busy;
        }

        return END_COMMAND();
    }

    return state - 2;
}
