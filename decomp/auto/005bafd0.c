#include "../types/net.h"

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
