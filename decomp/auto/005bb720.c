#include "../types/chain.h"

/* turns the step counter of the chain ahead by one, leaving the other bits of Chain_ResolveState alone */
static void NextResolveStep(void) {
    uint16_t state = Chain_ResolveState;
    uint8_t step = (uint8_t)state;
    uint8_t changed = (uint8_t)((((uint8_t)((state & 0xfffeu) + 2u)) ^ step) & 0xfeu);
    Chain_ResolveState = (uint16_t)(state ^ (uint16_t)changed);
}

/* jumps to step 100, which clears up after the effect that was worked off */
static void SetResolveStep100(void) {
    uint16_t state = Chain_ResolveState;
    Chain_ResolveState = (uint16_t)((state & 0xffc9u) | 0xc8u);
}

/* reports that the effect is worked off, as event 0xb1 with the place it belongs to in the low bits */
static void PostResolveEvent(uint32_t result, const Effect *effect) {
    uint32_t from = FIELD(uint16_t, effect, 2);
    uint32_t event = ((result & 0xffff0000u) | from) << 15;
    uint32_t place = (from >> 1) & 0x1fu;
    event |= 0xb1u;
    CALL(Event_Post, event, place, 1u, 0u);
}

/* nobody may answer any more, and every used up card on the table goes to the graveyard */
static void SendUsedUpToGrave(void) {
    Trigger_Count = (uint8_t)(Trigger_Count | 0x80u);
    uint32_t count = Chain_Length;
    for (uint32_t i = count; i != 0u; --i) {
        Effect *effect = &CHAIN_STATE.links[i - 1];
        if ((uint8_t)(FIELD(uint16_t, effect, 2) & 0x3eu) <= PLACE_FIELD << 1) {
            uint32_t player = effect->player;
            uint32_t place = effect->place;
            Place *spot = PLACE_OF(player, place);
            if (spot->card.id != 0 && spot->used_up)
                CALL(Place_SendToGraveBy, effect, player, place);
        }
    }
    NextResolveStep();
}

/* one step of working off the chain of effects, chosen by the step counter in Chain_ResolveState */
GAME_FN(0x5bb720, THISCALL, uint32_t, Chain_Resolve, (uint32_t self)) {
    uint32_t count = CHAIN_STATE.count;
    /* the effect being worked off is links[count - 1], the one it answers is links[count - 2] */
    Effect *effect = &CHAIN_STATE.links[(int32_t)count - 1];
    Effect *cause = count >= 2 ? &CHAIN_STATE.links[count - 2] : 0;
    uint32_t step = CHAIN_STATE.resolve_step;

    switch (step) {
    /* clear what set the chain off; a chain of one has nothing to show */
    case 0: {
        CHAIN_STATE.trigger_count = 0;
        Chain_AskState = (uint16_t)(Chain_AskState & 0xdfffu);
        if (count < 2u) {
            uint16_t state = Chain_ResolveState;
            Chain_ResolveState = (uint16_t)((state & 0xff09u) | 8u);
        } else {
            NextResolveStep();
        }
        return 1u;
    }

    /* show the links */
    case 1:
        CALL(Chain_ShowLinks, ADDR(Chain_Links), 1u);
        NextResolveStep();
        return 1u;

    case 2: {
        uint32_t idle = CALL(Windows_AreIdle);
        if (idle != 0u) {
            NextResolveStep();
        }
        return 1u;
    }

    case 3:
        NextResolveStep();
        return 1u;

    /* see whether it is negated */
    case 4: {
        uint32_t is_monster = CALL(Card_IsMonster, (self & 0xffff0000u) | effect->id);

        if (is_monster != 0u) {
            uint32_t has_flip = CALL(Card_HasFlipEffect, effect->id, 0);
            if (has_flip != 0u) {
                uint32_t harpies = CALL(Field_CountActiveBoth, KIND_HARPIE_LADY_2);
                if (harpies != 0u || effect->negated) {
                    PostResolveEvent(harpies, effect);
                    SetResolveStep100();
                    return 1u;
                }
            }
        } else {
            uint16_t from = FIELD(uint16_t, effect, 2);
            /* 0x2000 in the place word: part 1, the lasting effect of the card, has nothing to resolve here */
            if ((from & 0x3000u) != 0x2000u) {
                if (effect->negated) {
                    /* said again for one that already is */
                    PostResolveEvent(0, effect);
                    effect->negated = 1;
                } else {
                    uint32_t is_negated = CALL(Card_IsNegated, from & 1, (from >> 1) & 0x1f, effect->id);
                    if (is_negated != 0u) {
                        PostResolveEvent(is_negated, effect);
                        effect->negated = 1;
                    }
                }
            }
        }

        {
            uint16_t from = FIELD(uint16_t, effect, 2);
            if ((from & 0x3000u) != 0x2000u && effect->destroyed) {
                CALL(Place_DestroyNegated, &CHAIN_STATE.links[CHAIN_STATE.count], from & 1, (from >> 1) & 0x1f);
                SetResolveStep100();
            } else {
                GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = 0x0080u;
                NextResolveStep();
            }
        }
        return 1u;
    }

    /* tell the other side */
    case 5: {
        int32_t run_index = (int32_t)CALL(Effect_Find, (self & 0xffff0000u) | effect->id);
        if (run_index < 0 || *(uint32_t *)(uintptr_t)(ADDR(Effect_RunFn) + (uint32_t)run_index * 24u) == 0u) {
            Pending_Questions = Pending_Questions | 0x100000u;
            {
                uint16_t state = Chain_ResolveState;
                Chain_ResolveState = (uint16_t)((state & 0xff0fu) | 0x0eu);
            }
            return 1u;
        }

        if (CALL(Chain_IsTheirs, effect) != 0u) {
            uint8_t *frame = (uint8_t *)guest_frame();
            uint16_t sent_count = Chain_Count;
            uint32_t size = 0x16u;

            *(uint16_t *)(frame + 0x14) = sent_count;
            CALL(MemCopy, frame + 0x16, effect, sizeof(Effect));
            if (Chain_Count > 1u) {
                CALL(MemCopy, frame + 0x2a, cause, sizeof(Effect));
                size = 0x2au;
            }
            CALL(Net_Send, 0xf071u, (uint32_t)(uintptr_t)(frame + 0x14), size);
        }

        Pending_Questions = Pending_Questions & 0xffefffffu;
        NextResolveStep();
        return 1u;
    }

    /* run it */
    case 6: {
        if (CALL(Chain_IsTheirs, effect) != 0u) {
            NextResolveStep();
            return 1u;
        }

        uint32_t ran = CALL(Effect_Run, effect, cause);
        uint8_t old_step = Ask_RunStep;
        uint32_t changed = ((ran & 0xffu) ^ (uint32_t)old_step) & 0xffu;
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = (uint16_t)(GAME_VAR(uint16_t, ADDR(Ask_RunStep)) ^ (uint16_t)changed);
        if (Ask_RunStep != 0u) {
            return 1u;
        }

        Pending_Questions = Pending_Questions | 0x100000u;
        NextResolveStep();
        return 1u;
    }

    /* what happens to the card */
    case 7: {
        if ((Pending_Questions & 0x100000u) == 0u) {
            return 1u;
        }

        if (CALL(Chain_GoesToGrave, effect) != 0u) {
            CALL(Place_ChangeFlag, effect->player, effect->place, PLACE_FLAG_USED_UP, 1);
        }

        {
            if (effect->destroyed) {
                SetResolveStep100();
                return 1u;
            }

            if (effect->place > PLACE_FIELD || (FIELD(uint16_t, effect, 2) & 0x3000u) != 0) {
                SetResolveStep100();
                return 1u;
            }

            uint32_t stolen = CALL(Player_FindStolenCard, effect->player, effect->serial);
            if (stolen == 0u) {
                SetResolveStep100();
                return 1u;
            }

            uint32_t graverobber = CALL(Card_FromKind, KIND_GRAVEROBBER);
            CALL(Event_ShowCard, FIELD(uint8_t, effect, 2) & 1, graverobber);
            CALL(Player_TakeDamage, FIELD(uint8_t, effect, 2) & 1, 2000);
            SetResolveStep100();
            return 1u;
        }
    }

    /* the card is no longer in use */
    case 0x64: {
        if (effect->place <= PLACE_FIELD) {
            uint32_t player = effect->player;
            uint32_t place = effect->place;
            if (PLACE_OF(player, place)->in_use) {
                CALL(Place_ChangeFlag, player, place, PLACE_FLAG_IN_USE, 0);
                return 1;
            }
        }

        if (CALL(Field_Settle) == 0u) {
            NextResolveStep();
        }
        return 1u;
    }

    /* on to the link below */
    case 0x65:
        CALL(Duel_CheckWin);
        {
            if (--CHAIN_STATE.count != 0) {
                uint32_t state = GAME_VAR(uint32_t, ADDR(Chain_ResolveState));
                GAME_VAR(uint16_t, ADDR(Trigger_State)) = (uint16_t)(GAME_VAR(uint16_t,
                    ADDR(Trigger_State)) & 0x80ffu);
                Chain_AskState = (uint16_t)(Chain_AskState & 0xdfffu);
                Chain_ResolveState = (uint16_t)((state & 0xff03u) | 2u);
                return 1u;
            }
        }

        NextResolveStep();
        SendUsedUpToGrave();
        return 1u;

    case 0x66:
        SendUsedUpToGrave();
        return 1u;

    case 0x67:
        if (CALL(Field_Settle) == 0u) {
            CHAIN_STATE.triggers_off = 0;
            NextResolveStep();
        }
        return 1u;

    default:
        Chain_ResolveState = (uint16_t)(Chain_ResolveState & 0xfffeu);
        return 1u;
    }
}
