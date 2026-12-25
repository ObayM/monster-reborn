/* Building the chain of effects and running it backwards */
#include "../types/chain.h"
#include "../types/net.h"

/* posts an event for every link on the chain, or with only_last for its last link alone */
GAME_FN(0x5ba230, CDECLCALL, uint32_t, Chain_ShowLinks, (Effect *links, uint32_t only_last)) {
    if (only_last) {
        uint32_t count = FIELD(uint16_t, links, 0x140);
        uint32_t scaled = count * 5;
        uint16_t from = *(uint16_t *)((uint8_t *)links + (int32_t)(scaled * 4) - 0x12);
        return CALL(Event_Post, ((scaled & 0xffff0000u) | from) << 15 | KIND_AMAZONESS_PALADIN,
                    (from >> 1) & 0x1f, count, 0);
    }

    uint32_t previous = 0;
    int32_t index = 0;
    while (index < FIELD(uint16_t, links, 0x140)) {
        uint16_t from = links[index].from;
        previous = CALL(Event_Post, ((previous & 0xffff0000u) | from) << 15 | KIND_SWORD_ARM_OF_DRAGON,
                        (from >> 1) & 0x1f, index + 1, 0);
        index++;
    }
    return previous;
}

GAME_FN(0x5ba2c0, CDECLCALL, uint32_t, Windows_AreIdle, (void)) {
    return CALL(ChainMarks_IsAnimating) == 0;
}

/* whether a chain link belongs to the player away from this screen, once the duel runs over the net */
GAME_FN(0x5ba2d0, CDECLCALL, uint32_t, Chain_IsTheirs, (Effect *effect)) {
    if (!DUEL.phase.over_net)
        return 0;
    return (effect->by_other ^ effect->player ^ SEATS.viewer) & 1;
}

/* to the chain, or to the effects that wait to start one */
GAME_FN(0x5ba310, CDECLCALL, void, Chain_Add, (uint32_t on_chain, uint32_t packed, uint32_t serial, uint32_t value)) {
    if ((packed & 0xffff) == 0)
        return;

    /* over the network, when the turn player sits elsewhere, the move is reported instead of added here */
    uint8_t phase = Duel_Phase;
    if ((phase & 0x10) != 0 && ((((uint8_t)~Duel_Seats) ^ phase) & 1) == 0) {
        uint16_t message[6];
        message[0] = (uint16_t)on_chain;
        message[1] = (uint16_t)packed;
        message[2] = (uint16_t)(packed >> 16);
        message[3] = (uint16_t)value;
        message[4] = (uint16_t)(value >> 16);
        message[5] = (uint16_t)serial;
        CALL(Net_Send, 0xf072, message, 0xc);
        return;
    }

    Effect *effect;
    if (on_chain != 0)
        effect = &CHAIN[Chain_Count];
    else
        effect = &WAITING[Waiting_Count];
    CALL(MemZero, effect, sizeof(Effect));

    effect->id = (uint16_t)packed;

    /* packed: the card word in the low half, above it place, part, by_other, index and player */
    uint32_t fields = (((packed >> 24) & 1) << 2) | ((packed >> 21) & 3);
    fields = (fields << 6) | ((packed >> 25) & 0x3f);
    fields = (fields << 5) | ((packed >> 16) & 0x1f);

    /* from: player, place, index, part and by_other, from bit 0 up; the old top bit of the word is kept */
    uint32_t old_from = effect->from;
    uint32_t word = ((packed >> 31) ^ (old_from & 1)) & 1;
    word ^= old_from;
    word &= 0x8001;
    fields = (fields << 1) | word;
    effect->from = (uint16_t)fields;

    /* the serial number goes into the flags word, bits 5 to 12 */
    uint32_t flags = FIELD(uint16_t, effect, 4);
    flags = ((serial & 0xff) << 5) | (flags & 0xe01f);
    FIELD(uint16_t, effect, 4) = (uint16_t)flags;

    /* the value arrives as two 16-bit halves */
    FIELD(uint16_t, effect, 0x10) = (uint16_t)value;
    FIELD(uint16_t, effect, 0x12) = (uint16_t)(value >> 16);

    if (on_chain != 0)
        Chain_Count++;
    else
        Waiting_Count++;

    /* a card on the table that is used now counts as in use */
    uint16_t from = FIELD(uint16_t, effect, 2);
    if ((uint32_t)(from & 0x3e) <= 0x14 && (from & 0x3000) == 0)
        CALL(Place_ChangeFlag, from & 1, (from >> 1) & 0x1f, 1, 1);
}

/* queues an effect among the waiting ones when it may go off */
GAME_FN(0x5ba490, CDECLCALL, uint32_t, Effect_Queue, (uint32_t desc, uint32_t serial, uint32_t value)) {
    if (CALL(Effect_CanQueue, desc, serial, value)) {
        CALL(Chain_Add, 0, desc, serial, value);
        return 1;
    }
    return 0;
}

/* offers an effect that answers what just happened to the chain, trying it with each pending trigger */
GAME_FN(0x5ba4d0, CDECLCALL, uint32_t, Effect_QueueInResponse, (uint32_t desc, uint32_t serial, uint32_t can_data)) {
    uint16_t effect[10];    /* an Effect */
    effect[0] = (uint16_t)desc;
    uint32_t high = (desc >> 21 & 3) | (desc >> 24 & 1) << 2;
    effect[1] = (uint16_t)((high << 11 | (desc >> 16 & 0x1f)) << 1 | (desc >> 31 & 1));
    effect[2] = (uint16_t)((serial & 0xff) << 5);
    effect[3] = 0;
    effect[4] = 0;
    effect[5] = 0;
    effect[6] = 0;
    effect[7] = 0;
    effect[8] = 0;
    effect[9] = 0;

    if ((Trigger_State & 0x7f00) == 0) {
        if (CALL(Effect_CanActivate, effect, 0, can_data) == 0)
            return 0;
        uint32_t from = effect[1];
        uint32_t id = effect[0];
        uint32_t answer = ((((from & 0x3e) | from << 16) << 5 | (from & 0x4000)) << 1 | (from & 0x3000)) << 9 | id;
        return CALL(Chain_Add, 0, answer, serial, 0);
    }

    uint32_t i = 0;
    for (;;) {
        uint32_t kind = ((uint8_t *)ADDR(Trigger_Kinds))[i] & 0x3f;
        uint32_t from = effect[1] & 0xf03f;
        uint32_t low = ((uint16_t *)ADDR(Trigger_Places))[i * 2];
        effect[1] = (uint16_t)(from | kind << 6);
        uint32_t place = ((uint32_t *)ADDR(Trigger_Places))[i];
        effect[8] = (uint16_t)low;
        effect[9] = (uint16_t)(place >> 16);

        if (CALL(Effect_CanActivate, effect, 0, can_data) != 0) {
            from = effect[1];
            place = ((uint32_t *)ADDR(Trigger_Places))[i];
            uint32_t id = effect[0];
            uint32_t answer = ((((from & 0xfc0) | from << 12) << 4 | (from & 0x3e)) << 5 | (from & 0x4000)) << 1;
            answer = (answer | (from & 0x3000)) << 9 | id;
            return CALL(Chain_Add, 0, answer, serial, place);
        }

        i++;
        if ((int32_t)i >= (int32_t)((Trigger_State >> 8) & 0x7f))
            return 0;
    }
}

/* like Effect_QueueInResponse, but Chain_Add gets 1 and Effect_CanActivate its second argument from the caller */
GAME_FN(0x5ba6b0, CDECLCALL, uint32_t, Chain_AddInResponse,
        (uint32_t desc, uint32_t serial, uint32_t can_arg, uint32_t can_data)) {
    uint16_t effect[10];    /* an Effect */
    for (int i = 0; i < 10; i++)
        effect[i] = 0;

    uint32_t from = (desc >> 24) & 1;
    from <<= 2;
    from |= (desc >> 21) & 3;
    from <<= 11;
    from |= (desc >> 16) & 0x1f;
    from <<= 1;
    from |= (desc >> 31) & 1 & 0x8fc1;

    effect[0] = (uint16_t)desc;
    effect[1] = (uint16_t)from;
    effect[2] = (uint16_t)((serial & 0xff) << 5);

    if ((Trigger_State & 0x7f00) == 0) {
        if (CALL(Effect_CanActivate, effect, can_arg, can_data) == 0)
            return 0;
        from = effect[1];
        uint32_t answer = (from & 0x3e) | (from << 16);
        answer = (answer << 5) | (from & 0x4000);
        answer = (answer << 1) | (from & 0x3000);
        answer = (answer << 9) | effect[0];
        return CALL(Chain_Add, 1, answer, serial, 0);
    }

    uint32_t i = 0;
    for (;;) {
        uint8_t kind = ((uint8_t *)&Trigger_Kinds)[i];
        uint32_t place = ((uint32_t *)&Trigger_Places)[i];
        effect[1] = (uint16_t)((effect[1] & 0xf03f) | ((kind & 0x3f) << 6));
        effect[8] = (uint16_t)place;
        effect[9] = (uint16_t)(place >> 16);
        if (CALL(Effect_CanActivate, effect, can_arg, can_data) != 0) {
            place = ((uint32_t *)&Trigger_Places)[i];
            from = effect[1];
            uint32_t answer = (from & 0xfc0) | (from << 12);
            answer = (answer << 4) | (from & 0x3e);
            answer = (answer << 5) | (from & 0x4000);
            answer = (answer << 1) | (from & 0x3000);
            answer = (answer << 9) | effect[0];
            return CALL(Chain_Add, 1, answer, serial, place);
        }
        i++;
        if ((int32_t)i >= (int32_t)((Trigger_State >> 8) & 0x7f))
            return 0;
    }
}

GAME_FN(0x5ba860, CDECLCALL, uint32_t, Effect_QueueAlways, (uint32_t packed, uint32_t serial)) {
    return CALL(Chain_Add, 0, packed, serial, 0);
}

/* Sends the picked answer card over the network; while triggers are held it first tries which of them the card answers */
GAME_FN(0x5ba880, CDECLCALL, void, Chain_SendAnswer, (Effect *effect, uint32_t arg2, uint32_t arg3)) {
    uint32_t held = Trigger_State;
    if ((held & 0x7f00) == 0) {
        if (CALL(Effect_CanActivate, effect, arg2, arg3) == 0)
            return;
    } else {
        uint16_t *out = (uint16_t *)effect;
        int i = 0;
        if ((held >> 8 & 0x7f) == 0)
            return;
        for (;;) {
            /* Trigger_Kinds sits just past Trigger_State's own two bytes */
            effect->index = ((const uint8_t *)&Trigger_State + 2)[i];
            const uint8_t *info = (const uint8_t *)ADDR(Trigger_Places) + i * 4;
            out[8] = *(const uint16_t *)info;
            out[9] = *(const uint16_t *)(info + 2);
            if (CALL(Effect_CanActivate, effect, arg2, arg3) != 0)
                break;
            i++;
            if (!(i < (int)((Trigger_State >> 8) & 0x7f)))
                return;
        }
    }
    if (GAME_VAR(uint8_t, ADDR(Chain_AskStep)) & 0x80)   /* the answers_card bit of Chain_AskStep */
        CALL(Net_Send, 0xf056, effect, 0x14);
    else
        CALL(Net_Send, 0xf053, effect, 0x14);
}

/* Lays an answer that came over the network on the chain, or among the waiting effects */
GAME_FN(0x5ba960, CDECLCALL, uint32_t, Chain_Receive, (uint32_t on_chain, uint32_t src)) {
    Effect *effect;
    if (on_chain)
        effect = &CHAIN_STATE.links[CHAIN_STATE.count];
    else
        effect = &CHAIN_STATE.waiting[CHAIN_STATE.waiting_count];

    uint32_t ret = CALL(MemCopy, effect, src, 0x14);
    effect->cost_paid = 0;
    effect->flags &= ~0x1f;

    if (on_chain)
        CHAIN_STATE.count++;
    else
        CHAIN_STATE.waiting_count++;

    if (effect->place <= PLACE_FIELD && effect->part == 0)
        return CALL(Place_ChangeFlag, effect->player, effect->place, PLACE_FLAG_IN_USE, 1);
    return (ret & 0xffff0000) | effect->from;
}

/* moves the step of the chain being built (bits 1 to 7 of Chain_BuildState) on, add is twice the number of steps */
static void BuildStep_Skip(uint32_t add) {
    uint16_t state = Chain_BuildState;
    uint32_t low = state & 0xff;
    Chain_BuildState = (uint16_t)(state ^ ((((low & 0xfe) + add) ^ low) & 0xfe));
}

/* one step of building the chain: costs, targets and then the answers to the newest link */
GAME_FN(0x5bafd0, THISCALL, uint32_t, Chain_Build, (uint32_t self)) {
    uint16_t state = Chain_BuildState;
    uint32_t index = state >> 8;
    Effect *link = (Effect *)(ADDR(Chain_Links) + index * sizeof(Effect));
    /* 0xa55b2c is one link below Chain_Links */
    Effect *cause = (state & 0xff00) ? (Effect *)(0xa55b2cu + index * sizeof(Effect)) : NULL;
    uint16_t count = Chain_Count;
    Effect *last = (Effect *)(0xa55b2cu + (uint32_t)count * sizeof(Effect));

    uint8_t packet[0x54];
    uint8_t both[2 * sizeof(Effect)];    /* the link and the one it answers */

    uint32_t answer, value, i, links, triggers, length, id_high;
    uint16_t from, flags, word;
    Effect *to;

    if (count == 0) {
        Chain_ResolveState = (uint16_t)(Chain_ResolveState & 0xfffeu);
        Trigger_State &= 0xffff7fff;
        Chain_BuildState = (uint16_t)(state & 0xfffeu);
        return 1;
    }

    value = (state >> 1) & 0x7f;       /* the step */
    if (value > 14)
        goto L_done;
    switch (value) {
    case 0:  goto L_case0;
    case 1:  id_high = self & 0xffff0000; goto L_case1;
    case 2:  goto L_case2;
    case 3:  goto L_case3;
    case 4:  goto L_case4;
    case 5:  goto L_case5;
    case 6:  goto L_case6;
    case 7:  goto L_case7;
    case 8:  goto L_case8;
    case 9:  goto L_case9;
    case 10: goto L_case10;
    case 11: goto L_case11_check;
    case 12: goto L_case12;
    case 13: goto L_case13;
    case 14: goto L_case14;
    default: goto L_done;
    }

L_case0:
    Trigger_State |= 0x8000;
    Chain_BuildState = (uint16_t)(state & 0x00ffu);
    if (CALL(Duel_CheckWin) != 0)
        return 1;
    if (DUEL.phase.over_net) {
        triggers = (Trigger_State >> 8) & 0x7f;
        packet[0] = (uint8_t)triggers;
        length = 1;
        for (i = 0; i < triggers; ++i) {
            packet[length] = GAME_VAR(uint8_t, ADDR(Trigger_Kinds) + i);
            ++length;
            value = GAME_VAR(uint32_t, ADDR(Trigger_Places) + i * 4);
            packet[length + 0] = (uint8_t)value;
            packet[length + 1] = (uint8_t)(value >> 8);
            packet[length + 2] = (uint8_t)(value >> 16);
            packet[length + 3] = (uint8_t)(value >> 24);
            length += 4;
        }
        CALL(Net_Send, NET_TRIGGER_LIST, packet, length);
    }
    BuildStep_Skip(2);
    id_high = 0;
    goto L_case1;

L_case1:
    flags = link->flags;
    from = link->from;
    CALL(Event_ShowEffectAt, from & 1, (from >> 1) & 0x1f, id_high | (uint32_t)link->id, (flags >> 5) & 0xff);
    value = Pending_Questions;
    Ask_CostStep = (uint16_t)(Ask_CostStep & 0x00ffu);
    value &= 0xfffaffff;                    /* the cost and target answers */
    GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) &= 0xff00;
    Pending_Questions = value;
    goto L_next_step;

L_case2:
    answer = CALL(Effect_Find, link->id);
    from = link->from;
    if ((from & 0x8000) != 0 || (int32_t)answer == -1 || GAME_VAR(uint32_t, ADDR(Effect_CostFn) + answer * 24) == 0) {
        link->from = (uint16_t)(from | 0x8000);
        BuildStep_Skip(4);
        return 1;
    }
    if (CALL(Chain_IsTheirs, link) != 0) {
        CALL(MemCopy, both, link, sizeof(Effect));
        value = sizeof(Effect);
        if (cause != NULL) {
            CALL(MemCopy, both + sizeof(Effect), cause, sizeof(Effect));
            value = 2 * sizeof(Effect);
        }
        CALL(Net_Send, NET_ASK_COST, both, value);
    }
    BuildStep_Skip(2);
    GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) &= 0x00ff;
    goto L_case3;

L_case3:
    answer = CALL(Chain_IsTheirs, link);
    if (answer == 0) {
        answer = CALL(Effect_AskCost, link, cause);
        if (answer != 0) {
            from = link->from;
            link->from = (uint16_t)((from & 0x7fff) | ((int32_t)answer > 0 ? 0x8000 : 0));
            Pending_Questions |= 0x40000;        /* NET.cost_answered */
        }
    }
    if ((Pending_Questions & 0x40000) == 0)
        return 1;
    if (!link->cost_paid)
        goto L_cancel_cost;
    goto L_next_step;

L_case4:
    answer = CALL(Effect_Find, link->id);
    flags = link->flags;
    if ((flags & 1) != 0 || (int32_t)answer == -1 || GAME_VAR(uint32_t, ADDR(Effect_AskFn) + answer * 24) == 0) {
        link->flags = (uint16_t)(flags | 1);
        BuildStep_Skip(4);
        return 1;
    }
    if (CALL(Chain_IsTheirs, link) != 0) {
        CALL(MemCopy, both, link, sizeof(Effect));
        value = sizeof(Effect);
        if (cause != NULL) {
            CALL(MemCopy, both + sizeof(Effect), cause, sizeof(Effect));
            value = 2 * sizeof(Effect);
        }
        CALL(Net_Send, NET_ASK_TARGET, both, value);
    }
    BuildStep_Skip(2);
    GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) &= 0x00ff;
    goto L_case5;

L_case5:
    answer = CALL(Chain_IsTheirs, link);
    if (answer == 0) {
        answer = CALL(Effect_AskTarget, link, cause);
        if (answer != 0) {
            flags = link->flags;
            link->flags = (uint16_t)((flags & 0xfffe) | ((int32_t)answer > 0 ? 1 : 0));
            Pending_Questions |= 0x10000;        /* NET.target_answered */
        }
    }
    if ((Pending_Questions & 0x10000) == 0)
        return 1;
    if ((link->flags & 1) == 0)
        goto L_cancel_cost;
    goto L_next_step;

L_case6:
    from = link->from;
    if ((from & 0x8000) != 0 && (link->flags & 1) != 0) {
        word = Chain_BuildState;
        word = (uint16_t)(((uint32_t)(word & 0xff00) + 0x100) ^ (word & 0x00ff));      /* on to the next link */
        Chain_BuildState = word;
        goto L_more_links;
    }

    /* not paid or no target: take the link out of the chain */
    if ((from & 0x3e) <= PLACE_FIELD << 1)
        CALL(Place_ChangeFlag, from & 1, (from >> 1) & 0x1f, PLACE_FLAG_IN_USE, 0);

    word = (uint16_t)(Chain_Count - 1);
    Chain_Count = word;
    if (word == 0) {
        if ((Trigger_State & 0x7f00) != 0) {
            flags = Chain_AskState;
            Chain_AskState = (uint16_t)((flags & 0xbfff) | 0x2000);
        }
    }

    word = Chain_BuildState;
    i = word >> 8;
    links = Chain_Count;
    while ((int32_t)i < (int32_t)links) {
        to = (Effect *)(ADDR(Chain_Links) + i * sizeof(Effect));
        CALL(MemCopy, to, to + 1, sizeof(Effect));
        links = Chain_Count;
        ++i;
    }

L_more_links:
    word = (uint16_t)((Chain_BuildState >> 8) & 0xff);
    if ((uint32_t)word < (uint32_t)Chain_Count)
        goto L_next_link;
    BuildStep_Skip(2);
    goto L_case7;

L_case7:
    if (CALL(Field_Settle) != 0)
        return 1;
    if (CALL(Duel_CheckWin) != 0)
        return 1;
    if (Chain_Count >= 2)
        goto L_next_step;
    word = Chain_BuildState;
    Chain_BuildState = (uint16_t)((word & 0xff17) | 0x0016);
    return 1;

L_case8:
    CALL(Chain_ShowLinks, ADDR(Chain_Links), 0);
    goto L_next_step;

L_case9:
    if (CALL(Windows_AreIdle) == 0)
        return 1;
    goto L_next_step;

L_case10:
    BuildStep_Skip(2);
    goto L_case11_check;

L_case11_check:
    if (Chain_Count >= 16)
        goto L_done;
    answer = CALL(Player_HasChainable, last, 1 - (uint32_t)last->player);
    if (answer == 0)
        BuildStep_Skip(2);
    else
        Chain_AskState = (uint16_t)(Chain_AskState & 0xbfe0u);
    BuildStep_Skip(2);
    return 1;

L_case12:
    value = 1 - (uint32_t)last->player;
    goto L_ask;

L_case13:
    answer = CALL(Player_HasChainable, last, last->player);
    if (answer == 0)
        BuildStep_Skip(2);
    else
        Chain_AskState = (uint16_t)(Chain_AskState & 0xbfe0u);
    BuildStep_Skip(2);
    return 1;

L_case14:
    value = last->player;
    goto L_ask;

L_ask:
    if (CALL(Chain_AskPlayer, last, value) == 0)
        return 1;
    if (Chain_AskState & 0x4000)        /* a card was used */
        goto L_next_link;
    goto L_next_step;

L_cancel_cost:
    word = Chain_BuildState;
    Chain_BuildState = (uint16_t)((word & 0xff0d) | 0x000c);
    return 1;

L_next_link:
    word = Chain_BuildState;
    Chain_BuildState = (uint16_t)((word & 0xff03) | 0x0002);
    return 1;

L_next_step:
    BuildStep_Skip(2);
    return 1;

L_done:
    Trigger_State &= 0xffff00ff;
    Chain_AskState = (uint16_t)(Chain_AskState & 0xdfffu);
    Chain_BuildState = (uint16_t)(Chain_BuildState & 0xfffeu);
    word = Chain_Count;
    Chain_ResolveState = 1;
    Chain_Length = word;
    return 1;
}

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

/* whether the card behind an effect on the chain goes to the graveyard once the chain is done */
GAME_FN(0x5bbda0, CDECLCALL, uint32_t, Chain_GoesToGrave, (Effect *effect)) {
    if ((effect->from & 0x3000) != 0x2000) {
        if (effect->to_grave) {
            return 1;
        }

        uint32_t type = CALL(Card_Type, effect->id);
        if ((uint16_t)type < TYPE_TRAP) {
            return 0;
        }

        uint32_t icon = CALL(Card_SpellIcon, effect->id) & 0xffff;
        if ((int32_t)icon >= 2 && (int32_t)icon <= 4) {
            return 0;
        }

        uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;
        if ((int32_t)kind <= KIND_KUNAI_WITH_CHAIN) {
            if (kind == KIND_KUNAI_WITH_CHAIN || kind == KIND_COCOON_OF_EVOLUTION ||
                kind == KIND_SWORDS_OF_REVEALING_LIGHT) {
                return 0;
            }
        } else {
            if (kind == KIND_METALMORPH || kind == KIND_NIGHTMARES_STEELCAGE) {
                return 0;
            }
        }
        return 1;
    }

    return 0;
}

/* moves the waiting effects onto the chain, or runs the next step of building, resolving or asking */
GAME_FN(0x5bbe40, CDECLCALL, uint32_t, Chain_Run, (void)) {
    if (GAME_VAR(uint8_t, ADDR(Chain_BuildState)) & 1) {
        return CALL_CDECL(AT_Chain_Build);
    }
    if (GAME_VAR(uint8_t, ADDR(Chain_ResolveState)) & 1) {
        return CALL_CDECL(AT_Chain_Resolve);
    }
    if (Waiting_Count == 0) {
        if (GAME_VAR(uint32_t, ADDR(Chain_AskState)) & 0x2000) {
            if (CALL(Chain_AskTriggered) != 0) {
                Chain_AskState &= 0xdfff;
            }
            return 1;
        }
        return 0;
    }

    int32_t taken = 0;
    uint32_t dst = ADDR(Chain_Links);
    Chain_Count = 0;
    do {
        CALL(MemCopy, dst, dst - offsetof(ChainState, links), sizeof(Effect));
        uint16_t count = (uint16_t)(Chain_Count + 1);
        Chain_Count = count;
        if (count >= 16) break;
        taken++;
        dst += sizeof(Effect);
    } while (taken < (int32_t)Waiting_Count);

    int32_t total = (int32_t)Waiting_Count;
    if (taken < total && (total - taken) > 0) {
        int32_t moved = 0;
        uint32_t src = ADDR(Waiting_Effects) + (uint32_t)taken * sizeof(Effect);
        uint32_t rest = ADDR(Waiting_Effects);
        int32_t left;
        do {
            CALL(MemCopy, rest, src, sizeof(Effect));
            left = (int32_t)Waiting_Count - taken;
            moved++;
            src += sizeof(Effect);
            rest += sizeof(Effect);
        } while (moved < left);
    }
    Waiting_Count = (uint16_t)(Waiting_Count - (uint16_t)taken);
    Chain_BuildState = (Chain_Count != 0) ? 1 : 0;
    return 1;
}
