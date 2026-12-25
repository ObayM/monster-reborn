/* The chain of effects answering each other, and what sets off a card */
#pragma once
#include "duel.h"

/* what happened, for Trigger_Post: cards can answer it. Numbers that are missing are not understood */
enum trigger {
    TRIGGER_DRAW_PHASE_OVER = 1,
    TRIGGER_END_PHASE = 3,
    TRIGGER_NORMAL_SUMMON = 5,          /* face up */
    TRIGGER_FLIP_SUMMON = 6,
    TRIGGER_SPECIAL_SUMMON = 7,
    TRIGGER_SET_OR_TURNED = 8,          /* set, turned over or put in the other position */
    TRIGGER_BATTLE_CALCULATED = 0xd,
    TRIGGER_BATTLE_DAMAGE = 0xe,
    TRIGGER_EFFECT_DAMAGE = 0x10,
    TRIGGER_LIFE_GAINED = 0x11,
    TRIGGER_ATTACK = 0x12,
    TRIGGER_TARGET_FLIPPED = 0x13,      /* the attacked monster was face down */
    TRIGGER_DESTROYED_IN_BATTLE = 0x15,
    TRIGGER_BATTLE_ENDS = 0x16,
    TRIGGER_LINKED = 0x1a,              /* a card was equipped or tied to another */
    TRIGGER_DRAWN = 0x1b,
    TRIGGER_LEFT_TABLE = 0x1c,
    TRIGGER_DECK_TO_GRAVE = 0x1d,
    TRIGGER_DISCARDED = 0x1e,
    TRIGGER_HAND_TO_GRAVE = 0x1f,
};

/* the effects being chained, what set them off, and how far everybody is with asking and running them */
typedef struct ChainState {
    Effect waiting[32];             /* 0x000  Waiting_Effects, get their own chain when this one is done */
    Effect links[16];               /* 0x280  Chain_Links */
    uint16_t count;                 /* 0x3c0  Chain_Count */
    uint16_t length;                /* 0x3c2  Chain_Length */
    uint16_t waiting_count;         /* 0x3c4  Waiting_Count */
    uint16_t is_building : 1;       /* 0x3c6  Chain_BuildState, Chain_Build asks costs and targets */
    uint16_t build_step : 7;
    uint16_t build_index : 8;       /*        the link it's at */
    uint16_t is_resolving : 1;      /* 0x3c8  Chain_ResolveState, Chain_Resolve runs the effects from the last to the first */
    uint16_t resolve_step : 7;
    uint16_t : 8;
    uint8_t run_step;               /* 0x3ca  Ask_RunStep, how far the running effect (Run_..) is */
    uint8_t run_count;              /* 0x3cb  Ask_RunCount */
    uint16_t cost_step;             /* 0x3cc  Ask_CostStep, same for Cost_.. */
    uint8_t target_step;            /* 0x3ce  Ask_TargetStep, same for Ask_.. */
    uint8_t unknown3cf;
    uint16_t run_card;              /* 0x3d0  Run_Card */
    uint16_t unknown3d2;
    uint16_t trigger_holds : 8;     /* 0x3d4  Trigger_State, Trigger_Hold without a Trigger_Release yet */
    uint16_t trigger_count : 7;
    uint16_t triggers_off : 1;
    uint8_t trigger_kinds[16];      /* 0x3d6  Trigger_Kinds, enum trigger */
    uint16_t unknown3e6;
    uint32_t trigger_places[16];    /* 0x3e8  Trigger_Places, more about each, depends on the kind */
    uint16_t ask_player_step : 5;   /* 0x428  Chain_AskState, step of Chain_AskPlayer */
    uint16_t ask_triggered_step : 6;    /*    step of Chain_AskTriggered */
    uint16_t asked_player : 1;
    uint16_t turn_player : 1;
    uint16_t is_asking : 1;
    uint16_t was_used : 1;          /*        a card was used */
    uint16_t : 1;
    uint16_t ask_step : 7;          /* 0x42a  Chain_AskStep, of Chain_Ask */
    uint16_t answers_card : 1;      /*        asks for an answer to a card, not to something that happened */
    uint16_t : 8;
    Effect unknown42c;
    Effect trigger_answer;          /* 0x440  made up to try which cards fit */
    Effect answer;                  /* 0x454  Chain_AnswerCard */
    Effect answered;                /* 0x468  Chain_AnsweredCard */
    uint32_t discards_left;         /* 0x47c  Discard_Left */
    uint16_t fusion_needed[3];      /* 0x480  Fusion_Needed */
    uint16_t fusion_chosen[3];      /* 0x486  Fusion_Chosen */
} ChainState;
_Static_assert(sizeof(ChainState) == 0x48c && offsetof(ChainState, count) == 0x3c0 && offsetof(ChainState, run_card) == 0x3d0 && offsetof(ChainState, trigger_places) == 0x3e8 && offsetof(ChainState, answer) == 0x454 && offsetof(ChainState, fusion_needed) == 0x480, "ChainState");
#define CHAIN_STATE (*(ChainState *)ADDR(Waiting_Effects))
