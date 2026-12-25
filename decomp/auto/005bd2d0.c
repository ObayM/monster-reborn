#include "../types/net.h"
#include "../types/summon.h"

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
