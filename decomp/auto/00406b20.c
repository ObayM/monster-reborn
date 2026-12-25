#include "../types/anim.h"
#include "../cards.h"
#include "../types/duel_field.h"

/* advances the 7-bit state counter of the command */
typedef struct {
    uint8_t unknown_00[0x10];
    uint32_t serial;            /* 0x10  later the card view's spot is written here */
    SharedRef *next_effect;     /* 0x14 */
    uint32_t found;             /* 0x18  first the end of the effect list, then the card view looked up */
    SharedRef view;             /* 0x1c  to the card's view or pile */
    SharedRef effect;           /* 0x2c */
} ActivationFrame;

/* bumps the 7 bit step counter */
static void StepOn(void)
{
    uint32_t state = Command_State;

    state = state ^ (((state + 1) ^ state) & 0x7f);
    Command_State = state;
}

/* shows the card being activated and advances the command once its animation is done */
GAME_FN(0x406b20, CDECLCALL, void, Command_ShowActivation, (void))
{
    ActivationFrame *frame = (ActivationFrame *)guest_frame();

    uint32_t current = Event_Current;
    uint32_t player = (current >> 15) & 1;
    uint32_t card = CALL(Card_FromKind, current >> 16) & 0xffff;

    uint32_t arg = Event_Arg2;
    uint32_t place = arg & 0xff;
    uint32_t serial = (arg >> 8) & 0xff;
    uint32_t index = (arg >> 16) & 0xffff;

    frame->serial = serial;

    if (serial != 0) {
        uint32_t found = CALL(Card_FindLocation, serial);

        index = 0xffffffff;
        if ((found & 0xff) == player && ((found >> 8) & 0xff) == place)
            index = found >> 16;
    } else if (place == PLACE_GRAVE) {
        uint32_t kind = CALL(Card_Kind, card);

        if (CALL(Grave_CountKind, player, kind) == 0)
            index = 0xffffffff;
    }

    uint32_t state = Command_State & 0x7f;

    if (state == 0) {
        if (place == PLACE_GRAVE) {
            if (serial != 0) {
                if ((int32_t)index < 0) {
                    StepOn();
                    return;
                }
                if (index == (uint32_t)(PLAYER_OF(player)->grave_count - 1)) {
                    StepOn();
                    return;
                }
                CALL(Grave_BringSerialToTop, player, serial);
            } else {
                uint32_t kind = CALL(Card_Kind, card);

                if (CALL(Grave_CountKind, player, kind) == 0) {
                    StepOn();
                    return;
                }
                Pile *pile = (Pile *)CALL(CardViews_GetPile, player, PLACE_GRAVE);

                if (pile->card == card) {
                    StepOn();
                    return;
                }
                CALL(Grave_BringToTop, player, card);
            }
            CALL(Sound_PlayMenu, 7);
            uint32_t pile = CALL(CardViews_GetPile, player, PLACE_GRAVE);

            CALL(Pile_StartNewTop, pile, card);
        }
        StepOn();
        return;
    } else if (state == 1) {
        if ((CALL(CardViews_AnyMoving, (void *)(uintptr_t)Duel_CardViews) & 0xff) != 0)
            return;
        if (CALL(Card_IsMonster, card) != 0) {
            uint32_t kind = CALL(Card_Kind, card) & 0xffff;

            CALL(Reaction_OnCardPlayed, player, kind);
        }
        StepOn();
        return;
    } else if (state == 2) {
        DuelField *screen = DuelField_Instance;
        SharedRef *ref = (SharedRef *)screen->overlays.first;
        SharedRef *end = (SharedRef *)screen->overlays.last;

        frame->next_effect = ref;
        frame->found = (uint32_t)&screen->overlays.last;
        while (ref != end) {
            if (VCALL(ref->obj, EFFECT_IS_BUSY) & 0xff)
                return;
            ref = frame->next_effect + 1;
            frame->next_effect = ref;
            end = *(SharedRef **)frame->found;
        }

        SharedRef *view_ref = &frame->view;
        uint32_t view = CALL(CardViews_GetPile, player, place);

        view_ref->obj = (void *)view;
        view_ref->vtbl = ADDR(CardViewRef_Vtable);
        view_ref->prev = NULL;
        view_ref->next = NULL;

        if (view == 0) {
            frame->found = CALL(CardViews_Get, player, place, index);
            VCALL(view_ref, 4);
            view = frame->found;
            view_ref->obj = (void *)view;
            view_ref->prev = NULL;
            view_ref->next = NULL;
        }

        if (view == 0) {
            int32_t sum = place + index;

            if (sum <= 4) {
                view = CALL(CardViews_Get, player, sum, 0xff);
                VCALL(view_ref, 4);
                view_ref->obj = (void *)view;
                view_ref->prev = NULL;
                view_ref->next = NULL;
            }
        }

        SharedRef *effect_ref = &frame->effect;

        if (index != 0xffffffff && view != 0 && ((CardView *)view)->card == card) {
            uint32_t effect = CALL(Mem_Alloc, 0x12c);

            if (effect != 0) {
                uint32_t spot = CALL(CardView_GetSpot, view, &frame->serial);
                effect = CALL(ActivateEffect_Construct, effect, card, spot);
            }

            DuelField *now = DuelField_Instance;

            CALL(SharedRef_InitEffect, effect_ref, 0, 0);
            VCALL(effect_ref, 4);
            if (effect != 0) {
                effect_ref->obj = (void *)effect;
                effect_ref->prev = effect_ref;
                effect_ref->next = effect_ref;
            }

            CALL(Vector_InsertEffectRef, &now->overlays, now->overlays.last, effect_ref);
            CALL(SharedRef_DestructEffect, effect_ref);
        } else {
            uint32_t effect = CALL(Mem_Alloc, 0x134);

            if (effect != 0)
                effect = CALL(ShowCardEffect_Construct, effect, card);

            DuelField *now = DuelField_Instance;

            effect_ref->obj = NULL;
            effect_ref->vtbl = ADDR(EffectRef_Vtable);
            effect_ref->prev = NULL;
            effect_ref->next = NULL;
            CALL(SharedRef_Set, effect_ref, effect);

            CALL(Vector_InsertEffectRef, &now->overlays, now->overlays.last, effect_ref);
            CALL(SharedRef_DestructEffect, effect_ref);
        }

        VCALL(DuelField_Instance->card_panel, 0x24, card);

        uint32_t next_state = Command_State;

        view_ref->vtbl = ADDR(CardViewRef_Vtable);
        next_state = next_state ^ (((next_state + 1) ^ next_state) & 0x7f);
        Command_State = next_state;

        SharedRef *next = view_ref->next;

        if (next != NULL) {
            if (next == view_ref) {
                void *obj = view_ref->obj;

                if (obj != NULL)
                    VCALL(obj, CARDVIEW_DELETE, 1);
                return;
            } else {
                SharedRef *prev = view_ref->prev;

                next->prev = prev;
                prev->next = next;
                return;
            }
        }
        return;
    } else if (state == 3) {
        DuelField *screen = DuelField_Instance;
        for (SharedRef *ref = (SharedRef *)screen->overlays.first; ref != (SharedRef *)screen->overlays.last; ref++) {
            if (VCALL(ref->obj, EFFECT_IS_BUSY) & 0xff)
                return;
        }
        END_COMMAND();
        return;
    }
}
