#include "../types/duel.h"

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
static void PostResolveEvent(uint32_t result, uint32_t effect) {
    uint32_t from = *(uint16_t *)(uintptr_t)(effect + 2u);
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
        uint32_t link = ADDR(Chain_Links) + (i - 1u) * 0x14u;
        uint16_t from = *(uint16_t *)(uintptr_t)(link + 2u);
        if ((uint8_t)(from & 0x3eu) <= 0x14u) {
            uint32_t player = (uint32_t)(from & 1u);
            uint32_t place = (uint32_t)((from >> 1) & 0x1fu);
            uint32_t offset = player * 0xd44u + place * 0x90u;
            if ((*(uint32_t *)(uintptr_t)(ADDR(Place_Card) + offset) & 0xfffu) != 0u &&
                (*(uint8_t *)(uintptr_t)(ADDR(Place_State) + offset) & 4u) != 0u) {
                CALL(Place_SendToGraveBy, link, player, place);
            }
        }
    }
    NextResolveStep();
}

/* one step of working off the chain of effects, chosen by the step counter in Chain_ResolveState */
GAME_FN(0x5bb720, THISCALL, uint32_t, Chain_Resolve, (uint32_t self)) {
    uint32_t count = (uint32_t)Chain_Count;
    /* the effect being worked off is links[count - 1], the one it answers is links[count - 2] */
    uint32_t effect = 0xa55b2cu + count * 0x14u;
    uint32_t cause = (count >= 2u) ? (ADDR(Chain_LinkStack) + count * 0x14u) : 0u;
    uint32_t step = (GAME_VAR(uint32_t, ADDR(Chain_ResolveState)) >> 1) & 0x7fu;

    switch (step) {
    case 0: {
        GAME_VAR(uint16_t, ADDR(Trigger_State)) = (uint16_t)(GAME_VAR(uint16_t, ADDR(Trigger_State)) & 0x80ffu);
        Chain_AskState = (uint16_t)(Chain_AskState & 0xdfffu);
        if (count < 2u) {
            uint16_t state = Chain_ResolveState;
            Chain_ResolveState = (uint16_t)((state & 0xff09u) | 8u);
        } else {
            NextResolveStep();
        }
        return 1u;
    }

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

    case 4: {
        uint16_t card = *(uint16_t *)(uintptr_t)effect;
        uint32_t is_monster = CALL(Card_IsMonster, (self & 0xffff0000u) | (uint32_t)card);

        if (is_monster != 0u) {
            uint16_t flip_card = *(uint16_t *)(uintptr_t)effect;
            uint32_t has_flip = CALL(Card_HasFlipEffect, (uint32_t)flip_card, 0u);
            if (has_flip != 0u) {
                uint32_t harpies = CALL(Field_CountActiveBoth, KIND_HARPIE_LADY_2);
                if (harpies != 0u || (*(uint8_t *)(uintptr_t)(effect + 4u) & 4u) != 0u) {
                    PostResolveEvent(harpies, effect);
                    SetResolveStep100();
                    return 1u;
                }
            }
        } else {
            uint16_t from = *(uint16_t *)(uintptr_t)(effect + 2u);
            /* 0x2000 in the place word: part 1, the lasting effect of the card, has nothing to resolve here */
            if ((from & 0x3000u) != 0x2000u) {
                if ((*(uint8_t *)(uintptr_t)(effect + 4u) & 4u) != 0u) {
                    PostResolveEvent(0u, effect);
                    *(uint16_t *)(uintptr_t)(effect + 4u) = (uint16_t)(*(uint16_t *)(uintptr_t)(effect + 4u) | 4u);
                } else {
                    uint16_t negated_card = *(uint16_t *)(uintptr_t)effect;
                    uint32_t is_negated = CALL(Card_IsNegated, (uint32_t)(from & 1u),
                        (uint32_t)((from >> 1) & 0x1fu), (uint32_t)negated_card);
                    if (is_negated != 0u) {
                        PostResolveEvent(is_negated, effect);
                        *(uint16_t *)(uintptr_t)(effect + 4u) = (uint16_t)(*(uint16_t *)(uintptr_t)(effect + 4u) | 4u);
                    }
                }
            }
        }

        {
            uint16_t from = *(uint16_t *)(uintptr_t)(effect + 2u);
            if ((from & 0x3000u) != 0x2000u && (*(uint8_t *)(uintptr_t)(effect + 4u) & 2u) != 0u) {
                uint32_t slot = ADDR(Chain_Links) + (uint32_t)Chain_Count * 0x14u;
                CALL(Place_DestroyNegated, slot, (uint32_t)(from & 1u), (uint32_t)((from >> 1) & 0x1fu));
                SetResolveStep100();
            } else {
                GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = 0x0080u;
                NextResolveStep();
            }
        }
        return 1u;
    }

    case 5: {
        uint16_t card = *(uint16_t *)(uintptr_t)effect;
        int32_t run_index = (int32_t)CALL(Effect_Find, (self & 0xffff0000u) | (uint32_t)card);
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
            CALL(MemCopy, (uint32_t)(uintptr_t)(frame + 0x16), effect, 0x14u);
            if (Chain_Count > 1u) {
                CALL(MemCopy, (uint32_t)(uintptr_t)(frame + 0x2a), cause, 0x14u);
                size = 0x2au;
            }
            CALL(Net_Send, 0xf071u, (uint32_t)(uintptr_t)(frame + 0x14), size);
        }

        Pending_Questions = Pending_Questions & 0xffefffffu;
        NextResolveStep();
        return 1u;
    }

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

    case 7: {
        if ((Pending_Questions & 0x100000u) == 0u) {
            return 1u;
        }

        if (CALL(Chain_GoesToGrave, effect) != 0u) {
            uint16_t from = *(uint16_t *)(uintptr_t)(effect + 2u);
            CALL(Place_ChangeFlag, (uint32_t)(from & 1u), (uint32_t)((from >> 1) & 0x1fu), PLACE_FLAG_USED_UP, 1u);
        }

        {
            uint16_t flags = *(uint16_t *)(uintptr_t)(effect + 4u);
            if ((flags & 2u) != 0u) {
                SetResolveStep100();
                return 1u;
            }

            uint16_t from = *(uint16_t *)(uintptr_t)(effect + 2u);
            if ((uint8_t)(from & 0x3eu) > 0x14u || (from & 0x3000u) != 0u) {
                SetResolveStep100();
                return 1u;
            }

            uint32_t stolen = CALL(Player_FindStolenCard, (uint32_t)(from & 1u), (uint32_t)((flags >> 5) & 0xffu));
            if (stolen == 0u) {
                SetResolveStep100();
                return 1u;
            }

            uint32_t graverobber = CALL(Card_FromKind, KIND_GRAVEROBBER);
            CALL(Event_ShowCard, (uint32_t)(*(uint8_t *)(uintptr_t)(effect + 2u) & 1u), graverobber);
            CALL(Player_TakeDamage, (uint32_t)(*(uint8_t *)(uintptr_t)(effect + 2u) & 1u), 2000);
            SetResolveStep100();
            return 1u;
        }
    }

    case 0x64: {
        uint16_t from = *(uint16_t *)(uintptr_t)(effect + 2u);
        if ((uint8_t)(from & 0x3eu) <= 0x14u) {
            uint32_t player = (uint32_t)(from & 1u);
            uint32_t place = (uint32_t)((from >> 1) & 0x1fu);
            uint32_t offset = player * 0xd44u + place * 0x90u;
            if ((*(uint8_t *)(uintptr_t)(ADDR(Place_State) + offset) & 2u) != 0u) {
                CALL(Place_ChangeFlag, player, place, PLACE_FLAG_IN_USE, 0u);
                return 1u;
            }
        }

        if (CALL(Field_Settle) == 0u) {
            NextResolveStep();
        }
        return 1u;
    }

    case 0x65:
        CALL(Duel_CheckWin);
        {
            uint16_t left = (uint16_t)(Chain_Count - 1u);
            Chain_Count = left;
            if (left != 0u) {
                uint32_t state = GAME_VAR(uint32_t, ADDR(Chain_ResolveState));
                GAME_VAR(uint16_t, ADDR(Trigger_State)) = (uint16_t)(GAME_VAR(uint16_t, ADDR(Trigger_State)) & 0x80ffu);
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
            GAME_VAR(uint16_t, ADDR(Trigger_State)) = (uint16_t)(GAME_VAR(uint16_t, ADDR(Trigger_State)) & 0x7fffu);
            NextResolveStep();
        }
        return 1u;

    default:
        Chain_ResolveState = (uint16_t)(Chain_ResolveState & 0xfffeu);
        return 1u;
    }
}
