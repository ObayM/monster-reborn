#include "../types/duel.h"
#include "../types/std.h"

/* advances the 7-bit state counter of the command */
static void StateStep_406b20(void)
{
    uint32_t state = Command_State;

    state = state ^ (((state + 1) ^ state) & 0x7f);
    Command_State = state;
}

/* shows the card being activated and advances the command once its animation is done */
GAME_FN(0x406b20, CDECLCALL, void, Command_ShowActivation, (void))
{
    uint8_t *frame = (uint8_t *)guest_frame();

    uint32_t current = Event_Current;
    uint32_t player = (current >> 15) & 1;
    uint32_t card = CALL(Card_FromKind, current >> 16) & 0xffff;

    uint32_t arg = Event_Arg2;
    uint32_t place = arg & 0xff;
    uint32_t serial = (arg >> 8) & 0xff;
    uint32_t index = (arg >> 16) & 0xffff;

    FIELD(uint32_t, frame, 0x10) = serial;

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
                    StateStep_406b20();
                    return;
                }
                uint8_t grave_count = *(uint8_t *)(uintptr_t)(ADDR(Player_GraveCount) + (player & 1) * 0xd44);

                if (index == (uint32_t)((int32_t)grave_count - 1)) {
                    StateStep_406b20();
                    return;
                }
                CALL(Grave_BringSerialToTop, player, serial);
            } else {
                uint32_t kind = CALL(Card_Kind, card);

                if (CALL(Grave_CountKind, player, kind) == 0) {
                    StateStep_406b20();
                    return;
                }
                uint32_t pile = CALL(CardViews_GetPile, player, PLACE_GRAVE);

                if (*(uint32_t *)(uintptr_t)(pile + 0x10) == card) {
                    StateStep_406b20();
                    return;
                }
                CALL(Grave_BringToTop, player, card);
            }
            CALL(Sound_PlayMenu, 7);
            uint32_t pile = CALL(CardViews_GetPile, player, PLACE_GRAVE);

            CALL(Pile_StartNewTop, (void *)(uintptr_t)pile, card);
        }
        StateStep_406b20();
        return;
    } else if (state == 1) {
        if ((CALL(CardViews_AnyMoving, (void *)(uintptr_t)Duel_CardViews) & 0xff) != 0)
            return;
        if (CALL(Card_IsMonster, card) != 0) {
            uint32_t kind = CALL(Card_Kind, card) & 0xffff;

            CALL(Reaction_OnCardPlayed, player, kind);
        }
        StateStep_406b20();
        return;
    } else if (state == 2) {
        uint32_t base = (uint32_t)DuelField_Instance;
        uint32_t node = *(uint32_t *)(uintptr_t)(base + 0x132c);
        uint32_t end = *(uint32_t *)(uintptr_t)(base + 0x1330);

        FIELD(uint32_t, frame, 0x14) = node;
        FIELD(uint32_t, frame, 0x18) = base + 0x1330;

        while (node != end) {
            uint32_t obj = *(uint32_t *)(uintptr_t)(node + 4);
            uint32_t vtbl = *(uint32_t *)(uintptr_t)obj;

            if ((CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 4), (void *)(uintptr_t)obj) & 0xff) != 0)
                return;
            node = FIELD(uint32_t, frame, 0x14) + 0x10;
            FIELD(uint32_t, frame, 0x14) = node;
            uint32_t end_ptr = FIELD(uint32_t, frame, 0x18);

            end = *(uint32_t *)(uintptr_t)end_ptr;
        }

        SharedRef *view_ref = (SharedRef *)(frame + 0x1c);
        uint32_t view = CALL(CardViews_GetPile, player, place);

        view_ref->obj = (void *)(uintptr_t)view;
        view_ref->vtbl = ADDR(CardViewRef_Vtable);
        view_ref->prev = NULL;
        view_ref->next = NULL;

        if (view == 0) {
            uint32_t found = CALL(CardViews_Get, player, place, index);

            FIELD(uint32_t, frame, 0x18) = found;
            CALL_THIS(*(uint32_t *)(uintptr_t)(view_ref->vtbl + 4), view_ref);
            found = FIELD(uint32_t, frame, 0x18);
            view_ref->obj = (void *)(uintptr_t)found;
            view_ref->prev = NULL;
            view_ref->next = NULL;
            view = found;
        }

        if (view == 0) {
            int32_t sum = (int32_t)place + (int32_t)index;

            if (sum <= 4) {
                uint32_t found = CALL(CardViews_Get, player, (uint32_t)sum, 0xff);

                CALL_THIS(*(uint32_t *)(uintptr_t)(view_ref->vtbl + 4), view_ref);
                view_ref->obj = (void *)(uintptr_t)found;
                view_ref->prev = NULL;
                view_ref->next = NULL;
                view = found;
            }
        }

        SharedRef *effect_ref = (SharedRef *)(frame + 0x2c);

        if (index != 0xffffffff && view != 0 && *(uint32_t *)(uintptr_t)(view + 0x10) == card) {
            uint32_t allocated = CALL(Mem_Alloc, 0x12c);
            uint32_t effect = 0;

            if (allocated != 0) {
                uint32_t spot = CALL(CardView_GetSpot, (void *)(uintptr_t)view,
                                     (uint32_t)(uintptr_t)(frame + 0x10));

                effect = CALL(ActivateEffect_Construct, (void *)(uintptr_t)allocated, card, spot);
            }

            uint32_t base2 = (uint32_t)DuelField_Instance;

            CALL(SharedRef_InitEffect, effect_ref, 0, 0);
            CALL_THIS(*(uint32_t *)(uintptr_t)(effect_ref->vtbl + 4), effect_ref);
            if (effect != 0) {
                effect_ref->obj = (void *)(uintptr_t)effect;
                effect_ref->prev = effect_ref;
                effect_ref->next = effect_ref;
            }

            uint32_t end2 = *(uint32_t *)(uintptr_t)(base2 + 0x1330);

            CALL(Vector_InsertEffectRef, (void *)(uintptr_t)(base2 + 0x1328), end2,
                 (uint32_t)(uintptr_t)effect_ref);
            CALL(SharedRef_DestructEffect, effect_ref);
        } else {
            uint32_t allocated = CALL(Mem_Alloc, 0x134);
            uint32_t effect = 0;

            if (allocated != 0)
                effect = CALL(ShowCardEffect_Construct, (void *)(uintptr_t)allocated, card);

            uint32_t base2 = (uint32_t)DuelField_Instance;

            effect_ref->obj = NULL;
            effect_ref->vtbl = ADDR(EffectRef_Vtable);
            effect_ref->prev = NULL;
            effect_ref->next = NULL;
            CALL(SharedRef_Set, effect_ref, effect);

            uint32_t end2 = *(uint32_t *)(uintptr_t)(base2 + 0x1330);

            CALL(Vector_InsertEffectRef, (void *)(uintptr_t)(base2 + 0x1328), end2,
                 (uint32_t)(uintptr_t)effect_ref);
            CALL(SharedRef_DestructEffect, effect_ref);
        }

        uint32_t base3 = (uint32_t)DuelField_Instance;
        uint32_t card_views = base3 + 0x3c;
        uint32_t vtbl = *(uint32_t *)(uintptr_t)card_views;

        CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x24), (void *)(uintptr_t)card_views, card);

        uint32_t next_state = Command_State;

        view_ref->vtbl = ADDR(CardViewRef_Vtable);
        next_state = next_state ^ (((next_state + 1) ^ next_state) & 0x7f);
        Command_State = next_state;

        uint32_t next = (uint32_t)(uintptr_t)view_ref->next;

        if (next != 0) {
            if (next == (uint32_t)(uintptr_t)view_ref) {
                uint32_t obj = (uint32_t)(uintptr_t)view_ref->obj;

                if (obj != 0) {
                    uint32_t obj_vtbl = *(uint32_t *)(uintptr_t)obj;

                    CALL_THIS(*(uint32_t *)(uintptr_t)obj_vtbl, (void *)(uintptr_t)obj, 1);
                }
                return;
            } else {
                uint32_t prev = (uint32_t)(uintptr_t)view_ref->prev;

                *(uint32_t *)(uintptr_t)(next + 0xc) = prev;
                *(uint32_t *)(uintptr_t)(prev + 8) = next;
                return;
            }
        }
        return;
    } else if (state == 3) {
        uint32_t base = (uint32_t)DuelField_Instance;
        uint32_t node = *(uint32_t *)(uintptr_t)(base + 0x132c);
        uint32_t end = *(uint32_t *)(uintptr_t)(base + 0x1330);

        while (node != end) {
            uint32_t obj = *(uint32_t *)(uintptr_t)(node + 4);
            uint32_t vtbl = *(uint32_t *)(uintptr_t)obj;

            if ((CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 4), (void *)(uintptr_t)obj) & 0xff) != 0)
                return;
            node += 0x10;
            end = *(uint32_t *)(uintptr_t)(base + 0x1330);
        }
        Command_State &= ~0x4000u;
        return;
    }
}
