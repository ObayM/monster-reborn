#include "../types/std.h"

/* the effect views on the duel screen: the vector at DuelField+0x1328 holds shared refs to them, and each
 * answers its vtable slot 4 with a nonzero value while it is still running */

/* on to the next of the command's seven-bit steps, keeping the flag bits; returns the new state */
static uint32_t NextCommandStep(void) {
    uint32_t state = Command_State;
    uint32_t next = state ^ (((state + 1u) ^ state) & 0x7fu);
    Command_State = next;
    return next;
}

/* shows a card's effect being played: it waits for the effect views already on the screen, then gives every
 * matching card on the table an activation view, or shows the card's picture on its own when none matches */
GAME_FN(0x40aa40, CDECLCALL, uint32_t, Command_ShowCardEffect, (void)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t event_word = Event_Current;
    uint32_t player = (event_word & 0x8000u) >> 15;     /* whose card is played */
    FIELD(uint32_t, frame, 0x2c) = player;

    uint32_t id = CALL(Card_FromKind, event_word >> 16) & 0xffffu;

    FIELD(uint32_t, frame, 0x28) = Event_Arg2 & 0xffffu;    /* 0: only the player's own side */
    FIELD(uint32_t, frame, 0x14) = id;

    uint32_t state = Command_State & 0x7fu;

    if (state == 0) {
        if (CALL(Card_IsMonster, id) != 0) {
            uint32_t kind = CALL(Card_Kind, id) & 0xffffu;
            CALL(Reaction_OnCardPlayed, player, kind);
        }
        return NextCommandStep();
    }

    if (state == 1) {
        /* wait for the views already on the screen */
        Vector *views = &FIELD(Vector, DuelField_Instance, 0x1328);
        uint32_t ref = (uint32_t)views->first;
        if (ref != (uint32_t)views->last) {
            do {
                uint32_t view = *(uint32_t *)(ref + 4);
                uint32_t view_vtbl = *(uint32_t *)view;
                uint32_t busy = CALL_THIS(*(uint32_t *)(view_vtbl + 4), view);
                if ((uint8_t)busy != 0)
                    return busy;
                ref += 0x10;
            } while (ref != (uint32_t)views->last);
        }

        FIELD(uint32_t, frame, 0x20) = 0;    /* how many views were made */
        if (CALL(Card_IsMonster, id) != 0) {
            FIELD(uint32_t, frame, 0x1c) = 0;    /* first place to look */
            FIELD(uint32_t, frame, 0x18) = 4;    /* last one */
        } else {
            FIELD(uint32_t, frame, 0x1c) = 5;
            FIELD(uint32_t, frame, 0x18) = 10;
        }

        FIELD(uint32_t, frame, 0x24) = 0;    /* the side being looked at */
        for (;;) {
            int32_t side = (int32_t)FIELD(uint32_t, frame, 0x24);
            uint32_t arg = FIELD(uint32_t, frame, 0x28);
            uint32_t side_player = FIELD(uint32_t, frame, 0x2c);

            if (arg != 0 || side == (int32_t)side_player) {
                int32_t first = (int32_t)FIELD(uint32_t, frame, 0x1c);
                int32_t last = (int32_t)FIELD(uint32_t, frame, 0x18);

                if (first <= last) {
                    uint8_t *entry = (uint8_t *)(ADDR(Place_State) + (uint32_t)first * 0x90u +
                                                 ((uint32_t)side & 1u) * 0xd44u);
                    int32_t place = first;
                    do {
                        if ((*(uint32_t *)(entry - 0x8c) & 0xfffu) == id) {
                            uint32_t place_state = *(uint32_t *)entry;
                            uint32_t place_flags = *(uint8_t *)(entry - 0x86);
                            /* face up, not negated, not in use */
                            if ((((place_flags >> 1) & ~(place_state >> 5) & ~(place_state >> 1)) & 1u) != 0) {
                                uint32_t slot = CALL(CardViews_Get, (uint32_t)side, (uint32_t)place, 0);
                                if (slot != 0) {
                                    uint32_t object = CALL(Mem_Alloc, 0x12cu);
                                    uint32_t effect;
                                    if (object != 0) {
                                        uint32_t spot = CALL(CardView_GetSpot, slot,
                                            (uint32_t)(uintptr_t)(frame + 0x12));
                                        effect = CALL(ActivateEffect_Construct, object, id, spot);
                                    } else {
                                        effect = 0;
                                    }

                                    uint32_t vec = (uint32_t)DuelField_Instance + 0x1328u;
                                    uint8_t *node = frame + 0x30;

                                    CALL(SharedRef_InitEffect, (uint32_t)(uintptr_t)node, 0, 0);
                                    uint32_t node_vtbl = *(uint32_t *)node;
                                    CALL_THIS(*(uint32_t *)(node_vtbl + 4), (uint32_t)(uintptr_t)node);

                                    if (effect != 0) {
                                        FIELD(uint32_t, node, 0x04) = effect;
                                        FIELD(uint32_t, node, 0x0c) = (uint32_t)(uintptr_t)node;
                                        FIELD(uint32_t, node, 0x08) = (uint32_t)(uintptr_t)node;
                                    }

                                    uint32_t vec_end = *(uint32_t *)(vec + 8);
                                    CALL(Vector_InsertEffectRef, vec, vec_end, (uint32_t)(uintptr_t)node);
                                    CALL(SharedRef_DestructEffect, (uint32_t)(uintptr_t)node);

                                    FIELD(uint32_t, frame, 0x20) = FIELD(uint32_t, frame, 0x20) + 1;
                                }
                            }
                        }
                        place++;
                        entry += 0x90;
                    } while (place <= (int32_t)FIELD(uint32_t, frame, 0x18));
                }
            }

            side = (int32_t)FIELD(uint32_t, frame, 0x24);
            side++;
            FIELD(uint32_t, frame, 0x24) = (uint32_t)side;
            if (!(side < 2))
                break;
        }

        if (FIELD(uint32_t, frame, 0x20) == 0) {
            uint32_t object = CALL(Mem_Alloc, 0x134u);
            uint32_t effect;
            if (object != 0) {
                effect = CALL(ShowCardEffect_Construct, object, id);
            } else {
                effect = 0;
            }

            uint32_t vec = (uint32_t)DuelField_Instance + 0x1328u;
            uint8_t *node = frame + 0x30;

            FIELD(uint32_t, node, 0x04) = 0;
            FIELD(uint32_t, node, 0x0c) = 0;
            FIELD(uint32_t, node, 0x08) = 0;
            FIELD(uint32_t, node, 0x00) = ADDR(EffectRef_Vtable);

            CALL(SharedRef_Set, (uint32_t)(uintptr_t)node, effect);

            uint32_t vec_end = *(uint32_t *)(vec + 8);
            CALL(Vector_InsertEffectRef, vec, vec_end, (uint32_t)(uintptr_t)node);
            CALL(SharedRef_DestructEffect, (uint32_t)(uintptr_t)node);
        }

        {
            uint8_t *panel = (uint8_t *)DuelField_Instance + 0x3c;
            uint32_t panel_vtbl = *(uint32_t *)panel;
            CALL_THIS(*(uint32_t *)(panel_vtbl + 0x24), (uint32_t)(uintptr_t)panel, id);
        }
        return NextCommandStep();
    }

    if (state == 2) {
        /* wait for the views this step made */
        Vector *views = &FIELD(Vector, DuelField_Instance, 0x1328);
        uint32_t ref = (uint32_t)views->first;
        if (ref != (uint32_t)views->last) {
            do {
                uint32_t view = *(uint32_t *)(ref + 4);
                uint32_t view_vtbl = *(uint32_t *)view;
                uint32_t busy = CALL_THIS(*(uint32_t *)(view_vtbl + 4), view);
                if ((uint8_t)busy != 0)
                    return busy;
                ref += 0x10;
            } while (ref != (uint32_t)views->last);
        }

        uint32_t cleared = Command_State & ~0x4000u;
        Command_State = cleared;
        return cleared;
    }

    return state - 2u;
}
