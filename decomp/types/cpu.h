/* The computer player's plans */
#pragma once
#include "duel.h"

/* what the computer does in its main and battle phases, the functions Cpu_Step.. */
enum cpu_step {
    CPU_STEP_SHOW_MAIN, CPU_STEP_PLAY_FIRST, CPU_STEP_MAIN, CPU_STEP_PREPARE_BATTLE, CPU_STEP_BATTLE, CPU_STEP_SUMMON,
    CPU_STEP_POSITIONS, CPU_STEP_SET_CARDS,
};
/* an attack the computer thinks about */
typedef struct CpuAttack {
    union {
        uint16_t word;              /* 0x00 */
        struct {
            uint16_t : 1;
            uint16_t is_direct : 1;
            uint16_t is_found : 1;
            uint16_t is_good : 1;   /* worth it */
            uint16_t attacker : 3;  /* place */
            uint16_t target : 3;    /* place */
            uint16_t loses_attacker : 1;
            uint16_t beats_target : 1;
            uint16_t : 4;
        };
    };
    int16_t gain;                   /* 0x02  how much life it's worth */
} CpuAttack;
_Static_assert(sizeof(CpuAttack) == 4, "CpuAttack");

typedef struct CpuPlan {
    uint8_t step;                   /* 0x00  Cpu_MainStep, enum cpu_step */
    uint8_t position_place;         /* 0x01  the place Cpu_StepPositions and others are at */
    uint8_t substep;                /* 0x02  Cpu_SubStep */
    uint8_t unknown3;
    uint16_t graverobber_pick;      /* 0x04  Cpu_GraverobberPick */
    CpuAttack attack;               /* 0x06  Cpu_Attack, Cpu_AttackGain */
    uint16_t battle_losses;         /* 0x0a  Cpu_BattleLosses */
    uint16_t will_attack;           /* 0x0c  who attacked when the battle was played out in thought */
    uint16_t saved_can_attack;      /* 0x0e  the table before that, put back by Cpu_RestoreField */
    uint16_t saved_has_attacked;    /* 0x10 */
    uint16_t unknown12;
    Place saved_monsters[2][5];     /* 0x14 */
} CpuPlan;
_Static_assert(sizeof(CpuPlan) == 0x5b4 && offsetof(CpuPlan, saved_monsters) == 0x14, "CpuPlan");
#define CPU_PLAN (*(CpuPlan *)ADDR(Cpu_MainStep))
