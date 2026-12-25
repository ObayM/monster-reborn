/* Messages to and from the other player's computer */
#pragma once
#include "duel.h"
#include "events.h"

/* the first word of a message, what follows is in the comments */
enum net_message {
    NET_ERROR = 0xef00,
    NET_NONE = 0xf000,
    NET_RESULT = 0xf002,
    NET_RESULT_SEEN = 0xf003,
    NET_DECK = 0xf004,              /* counts of both decks, then the cards */
    NET_SEED = 0xf005,              /* for the random numbers */
    NET_CHAT = 0xf006,
    NET_EVENT = 0xf041,             /* Event */
    NET_EVENT_DONE = 0xf042,
    NET_ASK_TRIGGERED = 0xf051,     /* do you want to answer what happened? */
    NET_NO_TRIGGERED = 0xf052,
    NET_TRIGGERED = 0xf053,
    NET_ASK_CHAIN = 0xf054,         /* do you want to answer this card? */
    NET_NO_CHAIN = 0xf055,
    NET_CHAINED = 0xf056,
    NET_TRIGGER = 0xf057,           /* arguments of Trigger_Post */
    NET_TRIGGER_HOLD = 0xf058,      /* 1 Trigger_Hold, 0 Trigger_Release */
    NET_TRIGGER_LIST = 0xf059,      /* all of them */
    NET_SUMMON = 0xf05a,            /* Summon */
    NET_SUMMON_DONE = 0xf05b,
    NET_RUN_EFFECT = 0xf071,        /* its number in the chain, Effect, the one it answers */
    NET_CHAIN_ADD = 0xf072,         /* arguments of Chain_Add */
    NET_EFFECT_DONE = 0xf073,       /* the last two links */
    NET_ASK_TARGET = 0xf081,
    NET_TARGET = 0xf082,
    NET_ASK_COST = 0xf091,
    NET_COST = 0xf092,
    NET_QUESTION = 0xf0a1,          /* Question */
    NET_ANSWER = 0xf0a2,
};

typedef struct NetState {
    uint16_t message;               /* 0x000  Net_Message, enum net_message */
    uint8_t data[0x1fe];            /* 0x002 */
    uint16_t outgoing;              /* 0x200  Net_Outgoing */
    uint8_t outgoing_data[0xfe];    /* 0x202 */
    union {
        uint32_t pending;           /* 0x300  Pending_Questions */
        struct {
            uint32_t exchange_step : 3;     /* of Net_ExchangeDecks */
            uint32_t deck_came : 1;
            uint32_t seed_came : 1;
            uint32_t other_finished : 1;
            uint32_t summon_done : 1;
            uint32_t event_came : 1;        /* to be run */
            uint32_t event_done : 1;        /* the other side ran ours */
            uint32_t chain_asked : 1;
            uint32_t chain_answered : 1;
            uint32_t : 3;
            uint32_t question_answered : 1;
            uint32_t target_asked : 1;
            uint32_t target_answered : 1;
            uint32_t cost_asked : 1;
            uint32_t cost_answered : 1;
            uint32_t effect_came : 1;       /* to be run */
            uint32_t effect_done : 1;
            uint32_t unanswered : 4;        /* messages, see Net_CountUnanswered */
            uint32_t : 7;
        };
    };
    Effect card;                    /* 0x304  Pending_Card */
    Effect cause;                   /* 0x318  Pending_Cause, the effect it answers */
    Event event;                    /* 0x32c  Net_Event */
    uint8_t event_step;             /* 0x334  Net_EventStep */
    uint8_t cost_step;              /* 0x335  Pending_CostStep */
    uint8_t target_step;            /* 0x336  Pending_TargetStep */
    uint8_t run_step;               /* 0x337  Pending_RunStep */
    uint16_t has_cause : 1;         /* 0x338  Pending_HasCause */
    uint16_t link_number : 7;       /*        the effect's number in the chain */
    uint16_t : 8;
    uint16_t unknown33a;
} NetState;
_Static_assert(sizeof(NetState) == 0x33c && offsetof(NetState, pending) == 0x300 && offsetof(NetState, event) == 0x32c, "NetState");
#define NET (*(NetState *)ADDR(Net_Message))
