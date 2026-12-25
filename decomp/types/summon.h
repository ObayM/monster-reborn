/* The summon that is going on */
#pragma once
#include "duel.h"

enum summon_kind {
    SUMMON_NORMAL = 1, SUMMON_NORMAL_ASK = 2, SUMMON_FLIP = 3, SUMMON_SPECIAL = 4, SUMMON_SPECIAL_ASK = 5, SUMMON_ITSELF = 6,
};  /* the ones with ASK let the player choose the position */
/* bits of Summon.how */
enum summon_how { HOW_PROPERLY = 1, HOW_NORMAL = 2, HOW_SPECIAL = 4, HOW_FROM_GRAVE = 0x20 };

typedef struct Summon {
    union {
        uint32_t target;            /* 0x00  Summon_Target */
        struct {
            uint32_t player : 1;
            uint32_t place : 5;     /* where the monster goes */
            uint32_t from : 8;      /* index in the hand. Special summons: the pile in the low 4 bits */
            uint32_t face_up : 1;
            uint32_t defense : 1;
            uint32_t tribute1 : 3;  /* places of up to three tributes */
            uint32_t tribute2 : 3;
            uint32_t tribute3 : 3;
            uint32_t tributes : 3;  /* bit n: tribute n is given */
            uint32_t tribute_players : 3;   /* bit n: whose monster tribute n is */
            uint32_t : 1;
        };
    };
    uint16_t card;                  /* 0x04  Summon_Card */
    uint16_t unknown6;
    Card copy;                      /* 0x08  Summon_CardCopy */
    uint16_t how;                   /* 0x0c  Summon_How, enum summon_how */
    union {
        uint16_t state;             /* 0x0e  Summon_State */
        struct {
            uint16_t is_running : 1;
            uint16_t over_net : 1;  /* the other player's screen has to finish it, too */
            uint16_t kind : 3;      /* enum summon_kind */
            uint16_t step : 7;
            uint16_t : 4;
        };
    };
    uint16_t negate_step;           /* 0x10  Summon_NegateStep */
    uint16_t was_defense;           /* 0x12  Summon_WasDefense */
} Summon;
_Static_assert(sizeof(Summon) == 0x14 && offsetof(Summon, how) == 0xc, "Summon");
#define SUMMON (*(Summon *)ADDR(Summon_Target))
