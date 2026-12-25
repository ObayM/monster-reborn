/* Messages between the computers of a network duel */
#include "../types/net.h"
#include "../types/summon.h"

/* asks the other player over the network to pay the cost of their card, a step at a time */
GAME_FN(0x5a8b00, CDECLCALL, uint32_t, Pending_AskCost, (void)) {
    uint32_t cause = Pending_Cause ? ADDR(Pending_Cause) : 0;
    uint8_t step = NET.cost_step;

    if (step == 2) CALL(Net_Send, NET_COST, &NET.card, sizeof(Effect));
    if (step >= 2) return 1;
    if (step == 0) {
        Ask_CostStep &= 0xff;
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) &= 0xff;
        NET.cost_step = 1;
    }
    int32_t answer = CALL(Effect_AskCost, &NET.card, cause);
    if (answer) {
        NET.card.cost_paid = answer > 0;
        NET.cost_step++;
    }
    return 0;
}

/* asks the other player over the network to pick a target for their card, a step at a time */
GAME_FN(0x5a8be0, CDECLCALL, uint32_t, Pending_AskTarget, (void)) {
    uint32_t cause = Pending_Cause ? ADDR(Pending_Cause) : 0;
    uint8_t step = NET.target_step;

    if (step == 2) CALL(Net_Send, NET_TARGET, &NET.card, sizeof(Effect));
    if (step >= 2) return 1;
    if (step == 0) {
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) = 0;
        NET.target_step = 1;
    }
    int32_t answer = CALL(Effect_AskTarget, &NET.card, cause);
    if (answer) {
        NET.card.flags = (NET.card.flags & ~1) | (answer > 0);
        NET.target_step++;
    }
    return 0;
}

/* runs the other player's effect over the network, a step at a time */
GAME_FN(0x5a8c90, CDECLCALL, uint32_t, Pending_RunEffect, (void)) {
    uint32_t has_cause = NET.has_cause;
    uint8_t step = NET.run_step;

    if (step == 2) CALL(Net_Send, NET_EFFECT_DONE, &NET.card, (has_cause + 1) * sizeof(Effect));
    if (step >= 2) return 1;
    if (step == 0) {
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = 0x80;
        NET.run_step = 1;
    }
    Ask_RunStep = CALL(Effect_Run, &NET.card, has_cause ? ADDR(Pending_Cause) : 0);
    if (!Ask_RunStep) NET.run_step++;
    return 0;
}

/* carries out one step of what the other player still has to answer: cost, target, chain or effect */
GAME_FN(0x5a8d70, CDECLCALL, uint32_t, Pending_RunNext, (void)) {
    uint32_t waiting = Pending_Questions;

    if (waiting & 0x20000) {
        if (CALL(Pending_AskCost)) Pending_Questions &= ~0x20000u;
        return 1;
    }
    if (waiting & 0x8000) {
        if (CALL(Pending_AskTarget)) Pending_Questions &= ~0x8000u;
        return 1;
    }
    if (waiting & 0x200) {
        if (CALL(Chain_Ask)) Pending_Questions &= ~0x200u;
        return 1;
    }
    if (waiting & 0x80000) {
        if (CALL(Pending_RunEffect)) Pending_Questions &= ~0x80000u;
        return 1;
    }
    return 0;
}

/* carries on whatever the other computer still waits for, one step per call */
GAME_FN(0x5a8e00, THISCALL, uint32_t, Pending_Run, (void *self)) {
    CALL_THIS(AT_Pending_RunNext, self);
    return 0;
}

GAME_FN(0x5bd050, CDECLCALL, uint32_t, Net_SendWords, (uint32_t message, uint32_t word1, uint32_t word2, uint32_t word3))
{
    uint16_t words[3];
    words[0] = (uint16_t)word1;
    words[1] = (uint16_t)word2;
    words[2] = (uint16_t)word3;
    return CALL(Net_Send, message, words, 6, ((uint32_t)(uint16_t)word1 << 16) | (uint16_t)message);
}

GAME_FN(0x5bd090, CDECLCALL, uint32_t, Net_Send, (uint32_t message, uint32_t data, int32_t length)) {
    /* the message and its data go out from a buffer in the original's own stack frame */
    uint8_t *buf = (uint8_t *)guest_frame() + 8;
    *(uint16_t *)buf = (uint16_t)message;
    if (length > 0) {
        CALL(MemCopy, buf + 2, data, length);
    }
    CALL(Net_CountUnanswered, message & 0xffff, 1);
    return CALL(Net_SendPacket, buf, (uint32_t)length + 2);
}

/* One message more or fewer is still waiting for the other player's answer. */
GAME_FN(0x5bd0f0, CDECLCALL, uint32_t, Net_CountUnanswered, (uint32_t message, uint32_t add)) {
    uint32_t offset = message - NET_RESULT;
    if (offset > 0xa0) {
        return offset;
    }
    switch (message) {
    case NET_RESULT: case NET_RESULT_SEEN: case NET_EVENT: case NET_EVENT_DONE:
    case NET_ASK_TRIGGERED: case NET_NO_TRIGGERED: case NET_TRIGGERED:
    case NET_ASK_CHAIN: case NET_NO_CHAIN: case NET_CHAINED:
    case NET_SUMMON: case NET_SUMMON_DONE: case NET_RUN_EFFECT: case NET_EFFECT_DONE:
    case NET_ASK_TARGET: case NET_TARGET: case NET_ASK_COST: case NET_COST:
    case NET_QUESTION: case NET_ANSWER:
        if (add) {
            NET.unanswered++;
        } else {
            NET.unanswered--;
        }
        return NET.pending;
    default:
        return offset;
    }
}

/* sends this computer's deck and fusion deck to the other player */
GAME_FN(0x5bd210, CDECLCALL, uint32_t, Net_SendDeck, (void)) {
    uint32_t main_word = GAME_VAR(uint32_t, ADDR(Deck_MainCount));
    uint32_t fusion_word = GAME_VAR(uint32_t, ADDR(Deck_FusionCount));
    uint32_t main_count = main_word & 0xffff;
    uint32_t fusion_count = fusion_word & 0xffff;
    uint8_t *out = &GAME_VAR(uint8_t, ADDR(Net_Outgoing));

    Net_Outgoing = 0xf004u;
    Net_OutgoingData = (uint16_t)((fusion_word & 0xff) << 8 | (main_word & 0xff));

    if (main_count != 0) {
        uint8_t *src = &GAME_VAR(uint8_t, ADDR(Deck_Main));
        uint8_t *dst = out + 4;
        uint32_t pairs = main_count >> 1;

        while (pairs != 0) {
            *(volatile uint32_t *)dst = *(volatile uint32_t *)src;
            src += 4;
            dst += 4;
            --pairs;
        }
        if ((main_count & 1) != 0) {
            *(volatile uint16_t *)dst = *(volatile uint16_t *)src;
        }
    }

    if (fusion_count != 0) {
        uint8_t *src = &GAME_VAR(uint8_t, ADDR(Deck_Fusion));
        uint8_t *dst = out + (main_count + 2u) * 2u;
        uint32_t pairs = fusion_count >> 1;

        while (pairs != 0) {
            *(volatile uint32_t *)dst = *(volatile uint32_t *)src;
            src += 4;
            dst += 4;
            --pairs;
        }
        if ((fusion_count & 1) != 0) {
            *(volatile uint16_t *)dst = *(volatile uint16_t *)src;
        }
    }

    return CALL(Net_SendPacket, ADDR(Net_Outgoing), (main_count + fusion_count + 2u) * 2u);
}

/* Sends the other player a seed for the random numbers. */
GAME_FN(0x5bd2a0, CDECLCALL, uint32_t, Net_SendSeed, (void)) {
    uint32_t seed = CALL(Duel_GetSeed);
    Net_OutgoingData = (uint16_t)seed;
    Net_Outgoing = NET_SEED;
    Net_OutgoingData1 = (uint16_t)(seed >> 16);
    return CALL(Net_SendPacket, ADDR(Net_Outgoing), 6);
}

/* takes one message from the other player and does what it asks for */
GAME_FN(0x5bd2d0, CDECLCALL, uint32_t, Net_Receive, (void)) {
    if (NET.other_finished) {
        CALL(NetPeer_Disconnect);
        return 1;
    }

    NET.message = NET_NONE;
    uint32_t length = CALL(Net_ReadPacket, ADDR(Net_Message));
    if (length == 0) {
        if (CALL(NetPeer_HasBothPlayers) == 0)
            goto lost;
        if (CALL(Net_IsLost) != 0)
            goto lost;
        return 1;
    }

    CALL(Net_CountUnanswered, NET.message, 0);
    uint32_t message = NET.message;

    if (message > NET_CHAINED) {
        switch (message) {
        case NET_TRIGGER: {
            uint32_t player = Net_Data;
            uint32_t kind = Net_Data1;
            uint32_t places_low = Net_Data2;
            uint32_t places_high = Net_Data3;
            CALL(Trigger_Post, player, kind, places_high << 16 | places_low);
            return 1;
        }
        case NET_TRIGGER_HOLD: {
            uint16_t hold = Net_Data;
            if (hold == 0)
                CALL(Trigger_Release);
            else if (hold == 1)
                CALL(Trigger_Hold);
            return 1;
        }
        case NET_TRIGGER_LIST: {
            uint32_t count = NET.data[0];
            uint32_t others = Trigger_State & 0x80ff;
            GAME_VAR(uint16_t, ADDR(Trigger_State)) = (uint16_t)(others | (count & 0x7f) << 8);
            for (uint32_t i = 0; i < count; i++) {
                uint8_t *record = &NET.data[1 + i * 5];
                uint8_t kind = record[0];
                uint32_t place = FIELD(uint32_t, record, 1);
                FIELD(uint8_t, ADDR(Trigger_Kinds), i) = kind;
                FIELD(uint32_t, ADDR(Trigger_Places), i * 4) = place;
            }
            return 1;
        }
        case NET_SUMMON:
            CALL(MemCopy, ADDR(Summon_Target), NET.data, sizeof(Summon));
            CALL(Summon_StartReceived);
            return 1;
        case NET_SUMMON_DONE:
            NET.summon_done = 1;
            return 1;
        case NET_RUN_EFFECT: {
            uint32_t number = NET.data[0];
            NET.link_number = number;
            NET.has_cause = NET.link_number > 1;
            CALL(MemCopy, &NET.card, &NET.data[2], 2 * sizeof(Effect));
            GAME_VAR(uint16_t, ADDR(Pending_TargetStep)) &= 0x00ff;     /* NET.run_step */
            NET.effect_came = 1;
            return 1;
        }
        case NET_CHAIN_ADD: {
            uint32_t arg1 = Net_Data;
            uint32_t arg2 = GAME_VAR(uint32_t, ADDR(Net_Data1));
            uint32_t arg3 = Net_Data5;
            uint32_t arg4 = GAME_VAR(uint32_t, ADDR(Net_Data3));
            CALL(Chain_Add, arg1, arg2, arg3, arg4);
            return 1;
        }
        case NET_EFFECT_DONE: {
            NET.effect_done = 1;
            uint16_t links = (uint16_t)GAME_VAR(uint32_t, ADDR(Chain_Count));
            /* 0xa55b2c is one link below Chain_Links */
            CALL(MemCopy, 0xa55b2cu + (uint32_t)links * sizeof(Effect), NET.data, sizeof(Effect));
            if (Chain_Count > 1) {
                links = (uint16_t)GAME_VAR(uint32_t, ADDR(Chain_Count));
                CALL(MemCopy, ADDR(Chain_LinkStack) + (uint32_t)links * sizeof(Effect), &NET.data[sizeof(Effect)],
                     sizeof(Effect));
            }
            return 1;
        }
        case NET_ASK_TARGET:
            Pending_Cause = 0;
            CALL(MemCopy, &NET.card, NET.data, length);
            GAME_VAR(uint16_t, ADDR(Pending_TargetStep)) &= 0xff00;
            NET.target_asked = 1;
            return 1;
        case NET_TARGET: {
            NET.target_answered = 1;
            uint32_t index = Chain_BuildState >> 8;
            CALL(MemCopy, &CHAIN[index], NET.data, sizeof(Effect));
            return 1;
        }
        case NET_ASK_COST:
            Pending_Cause = 0;
            CALL(MemCopy, &NET.card, NET.data, length);
            GAME_VAR(uint16_t, ADDR(Net_EventStep)) &= 0xff;            /* NET.cost_step */
            NET.cost_asked = 1;
            return 1;
        case NET_COST: {
            NET.cost_answered = 1;
            uint32_t index = Chain_BuildState >> 8;
            CALL(MemCopy, &CHAIN[index], NET.data, sizeof(Effect));
            return 1;
        }
        case NET_QUESTION: {
            uint32_t viewer = SEATS.viewer;
            uint32_t what = Net_Data;
            CALL(Question_AskWith, viewer, what, &NET.data[2], 8);
            GAME_VAR(uint8_t, ADDR(Question_State)) |= 1;        /* DUEL.question.over_net */
            return 1;
        }
        case NET_ANSWER:
            CALL(MemCopy, DUEL.question.results, NET.data, sizeof(DUEL.question.results));
            NET.question_answered = 1;
            return 1;
        default:
            goto bad_message;
        }
    } else if (message == NET_CHAINED) {
        CALL(Chain_Receive, 1, NET.data);
        Chain_AskStateHigh |= 0x40;
        NET.chain_answered = 1;
        return 1;
    } else if (message > NET_EVENT) {
        switch (message) {
        case NET_EVENT_DONE:
            NET.event_done = 1;
            return 1;
        case NET_ASK_TRIGGERED:
            Chain_AskStep &= 0xff00;
            NET.chain_asked = 1;
            return 1;
        case NET_NO_TRIGGERED:
        case NET_NO_CHAIN:
            NET.chain_answered = 1;
            return 1;
        case NET_TRIGGERED:
            CALL(Chain_Receive, 0, NET.data);
            Chain_AskStateHigh |= 0x40;
            NET.chain_answered = 1;
            return 1;
        case NET_ASK_CHAIN: {
            CALL(MemCopy, ADDR(Chain_AnsweredCard), NET.data, sizeof(Effect));
            uint16_t step = Chain_AskStep;
            Chain_AskStep = (uint16_t)((step & 0xff80) | 0x80);
            NET.chain_asked = 1;
            return 1;
        }
        default:
            goto bad_message;
        }
    } else if (message == NET_EVENT) {
        uint32_t number = Net_Data;
        uint32_t arg1 = Net_Data1;
        uint32_t arg2 = Net_Data2;
        uint32_t arg3 = Net_Data3;
        CALL(Event_Receive, number, arg1, arg2, arg3);
        return 1;
    } else if (message > NET_RESULT_SEEN) {
        if (message == NET_DECK) {
            uint16_t my_count = NET.data[0];
            uint16_t their_count = NET.data[1];
            Net_DeckCount = my_count;
            Deck_OpponentCount = their_count;
            Net_SideCount = 0;
            uint32_t words = 1;

            if (my_count != 0) {
                uint32_t from = ADDR(Net_Data1);
                uint32_t to = ADDR(Deck_Opponent);
                uint32_t i = 0;
                do {
                    uint16_t card = GAME_VAR(uint16_t, from);
                    ++words;
                    GAME_VAR(uint16_t, to) = card;
                    ++i;
                    from += 2;
                    to += 2;
                } while ((int32_t)i < (int32_t)(uint32_t)Net_DeckCount);
            }

            if (Deck_OpponentCount != 0) {
                uint32_t from = ADDR(Net_Data) + words * 2;
                uint32_t to = ADDR(Net_DeckBuffer);
                uint32_t i = 0;
                do {
                    uint16_t card = GAME_VAR(uint16_t, from);
                    from += 2;
                    GAME_VAR(uint16_t, to) = card;
                    ++i;
                    to += 2;
                } while ((int32_t)i < (int32_t)(uint32_t)Deck_OpponentCount);
            }

            NET.deck_came = 1;
            return 1;
        }
        if (message == NET_SEED) {
            uint32_t seed = (GAME_VAR(uint32_t, ADDR(Net_Data1)) & 0xffff) << 16 | (uint32_t)Net_Data;
            CALL(Duel_SetSeed, seed);
            NET.seed_came = 1;
            return 1;
        }
        if (message == NET_CHAT) {
            uint32_t text = CALL(Dialog_Text, (uint32_t)Net_Data + 0x9c4);
            CALL(Chat_AddLine, 1, text);
            return 1;
        }
        goto bad_message;
    } else if (message == NET_RESULT_SEEN) {
        NET.other_finished = 1;
        return 1;
    } else if (message == NET_ERROR) {
        goto lost;
    } else if (message == NET_NONE) {
        return 1;
    } else if (message == NET_RESULT) {
        uint16_t theirs = Net_Data;
        NET.other_finished = 1;
        uint32_t result = theirs < 3 ? 3 - (uint32_t)theirs : 3;
        DUEL.phase.result = result;
        CALL(Match_AddResult, DUEL.phase.result);
        CALL(Net_SendWords, NET_RESULT_SEEN, 0, 0, 0);
        return 1;
    } else {
        goto bad_message;
    }

bad_message:
    CALL(Net_SendWords, NET_ERROR, 0, 0, 0);
lost:
    DUEL.phase.net_lost = 1;
    return 0;
}

GAME_FN(0x5bdab0, CDECLCALL, void, Net_SetLost, (void)) {
    DUEL.phase.net_lost = 1;
}

GAME_FN(0x5bdac0, CDECLCALL, uint32_t, Net_IsLost, (void)) {
    return DUEL.phase.net_lost;
}

/* still waiting for the other player: messages of ours are unanswered, or it's their turn over the network */
GAME_FN(0x5bdad0, CDECLCALL, uint32_t, Net_IsWaiting, (void)) {
    if (Command_State & 0x4000)
        return 0;
    int32_t their_turn = DUEL.phase.over_net && DUEL.phase.player != SEATS.viewer;

    return NET.unanswered + their_turn > 0;
}

GAME_FN(0x5bdb20, CDECLCALL, void, Net_Reset, (void)) {
    CALL(MemZero, &NET, sizeof(NET));
    DUEL.phase.net_lost = 0;
}

/* moves the exchange of decks and random seed one step along, 1 when there's nothing left to do */
GAME_FN(0x5bdb40, CDECLCALL, uint32_t, Net_ExchangeDecks, (void)) {
    uint32_t pending;

    if (CALL(Net_Receive) == 0)
        return 1;

    switch (Pending_Questions & 7) {
    case 0:
        CALL(Net_SendDeck);
        pending = Pending_Questions;
        Pending_Questions = pending ^ (((pending + 1) ^ pending) & 7);
        return 0;
    case 1:
        if ((Pending_Questions & 8) == 0)
            return 0;
        pending = Pending_Questions;
        Pending_Questions = pending ^ (((pending + 1) ^ pending) & 7);
        return 0;
    case 2:
        if (CALL(NetPeer_AmHost) != 0) {
            CALL(Net_SendSeed);
        } else if ((Pending_Questions & 0x10) == 0) {
            return 0;
        }
        pending = Pending_Questions;
        Pending_Questions = pending ^ (((pending + 1) ^ pending) & 7);
        return 0;
    default:
        return 1;
    }
}
