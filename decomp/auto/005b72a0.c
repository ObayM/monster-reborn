#include "../cards.h"
#include "../types/cpu.h"

#define NEXT_IS(step) (CPU_PLAN.substep = (step))

static int may_summon(void)
{
    return CALL(Player_CanNormalSummon, TURN_OF) || CALL(Player_CanSetMonster, TURN_OF);
}
#define HAS_SUMMONED (GAME_VAR(uint32_t, ADDR(Player_State) + TURN_OF * SIDE) & 0x20000)

/* The computer's main phase: try to summon something useful, then use monsters and spells. */
GAME_FN(0x5b72a0, CDECLCALL, uint32_t, Cpu_StepMain, (void))
{
    int32_t pick;
    switch (CPU_PLAN.substep) {
    case 0:
        if (!Duel_Turn) return 1;
        if (HAS_SUMMONED || !CALL(Cpu_CanAffordChainEnergy, TURN_OF) || !may_summon()) break;
        if ((int)CALL(Field_CountActiveExcept, 1 - TURN_OF, KIND_SWORDS_OF_REVEALING_LIGHT, -1) > 0) break;
        if ((int)CALL(Cpu_PickCheapTribute, TURN_OF, -1, 1) >= 0)
            pick = CALL(Cpu_PickSummonToAttack, TURN_OF, 1);
        else
            pick = CALL(Cpu_ForecastBattles, TURN_OF) ? CALL(Cpu_PickSummonToAttack, TURN_OF, 0) : -1;
        if (pick == -1)
            pick = CALL(Cpu_PickSummonToAttack, TURN_OF, -1);
        if (pick >= 0 && !CALL(Cpu_Summon, TURN_OF, pick, 0)) return 0;
        break;
    case 1:
        if (CALL(Cpu_ForecastBattles, TURN_OF)) return 1;
        Cpu_MainStep &= 0xff;
        break;
    case 2:
        if (!CALL(Cpu_UseMonsters, TURN_OF)) break;
        NEXT_IS(0);
        return 0;
    case 3:
        if (!CALL(Cpu_PlayBeforeBattle, TURN_OF)) break;
        NEXT_IS(0);
        return 0;
    case 4:
        if (!CALL(Cpu_CanAffordChainEnergy, TURN_OF) || HAS_SUMMONED || !may_summon()) break;
        pick = CALL(Cpu_PickSummon, TURN_OF);
        if (pick < 0 || CALL(Cpu_PickSummonPosition, TURN_OF, ID(ADDR(Player_Hand) + TURN_OF * SIDE + pick * 4), 0, 0)) return 1;
        if (CALL(Cpu_Summon, TURN_OF, pick, 0)) NEXT_IS(1);
        return 0;
    default: return 1;
    }
    CPU_PLAN.substep++;
    return 0;
}
