/* The battle that is going on */
#pragma once
#include "duel.h"

/* one side of a fight, a copy that stays when the monster is gone */
typedef struct Fighter {
    union {
        uint16_t flags;             /* 0x00 */
        struct {
            uint16_t player : 1;
            uint16_t place : 3;
            uint16_t is_destroyed : 1;
            uint16_t in_defense : 1;
            uint16_t reflects : 1;      /* the damage goes to the other player */
            uint16_t own_damage : 1;    /* the damage comes from this player's own card */
            uint16_t serial : 8;
        };
    };
    uint16_t card;                  /* 0x02 */
    int32_t attack;                 /* 0x04 */
    int32_t defense;                /* 0x08 */
    uint32_t damage;                /* 0x0c  what its player loses */
} Fighter;
_Static_assert(sizeof(Fighter) == 0x10, "Fighter");

typedef struct Battle {
    union {
        uint16_t state;             /* 0x000  Battle_State */
        struct {
            uint16_t attacker : 1;  /* the attacking player */
            uint16_t defender : 1;  /* the other one */
            uint16_t is_direct : 1; /* at the player, not at a monster */
            uint16_t is_paid : 1;   /* the attacker paid for its attack */
            uint16_t costs_done : 1;    /* the other cards that make attacks cost something, too */
            uint16_t zero_attack : 1;   /* the attacker fights with 0 */
            uint16_t by_effect : 1; /* carried on from an effect, Battle_FinishFight */
            uint16_t new_target : 1;    /* the target has to be picked again */
            uint16_t attacker_place : 3;
            uint16_t target_place : 3;
            uint16_t : 2;
        };
    };
    uint16_t flipped_card;          /* 0x002  Battle_FlippedCard */
    Fighter fighters[2];            /* 0x004  Battle_Fighters, by player number */
    Place attacker_copy;            /* 0x024  Battle_AttackerCard, the monster as it was when the fight began */
    Place target_copy;              /* 0x0b4  Battle_TargetCard */
    uint8_t monster_count;          /* 0x144  Battle_TargetCount, the defender's monsters */
    uint8_t target_count;           /* 0x145  how many of them can be attacked */
    uint16_t attacker_serial;       /* 0x146  Battle_AttackerSerial */
    uint16_t target_serial;         /* 0x148  Battle_TargetSerial */
    uint16_t unknown;
} Battle;
_Static_assert(sizeof(Battle) == 0x14c && offsetof(Battle, target_copy) == 0xb4 && offsetof(Battle, attacker_serial) == 0x146, "Battle");
#define BATTLE (*(Battle *)ADDR(Battle_State))
