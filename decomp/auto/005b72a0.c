#include "../cards.h"

#define NEXT_IS(step) (GAME_VAR(uint8_t, Cpu_SubStep) = (step))

static int may_summon(void)
{
    return CALL(Player_CanNormalSummon, TURN_OF) || CALL(Player_CanSetMonster, TURN_OF);
}
#define HAS_SUMMONED (GAME_VAR(uint32_t, Player_State + TURN_OF * SIDE) & 0x20000)

GAME_FN(0x5b72a0, CDECLCALL, uint32_t, Cpu_StepMain, (void))
{
    int32_t i;
    switch (GAME_VAR(uint8_t, Cpu_SubStep)) {
    case 0:
        if (!GAME_VAR(uint16_t, Duel_Turn)) return 1;
        if (HAS_SUMMONED || !CALL(Cpu_CanAffordChainEnergy, TURN_OF) || !may_summon()) break;
        if ((int)CALL(Field_CountActiveExcept, 1 - TURN_OF, 0x15b, -1) > 0) break;
        if ((int)CALL(Cpu_PickCheapTribute, TURN_OF, -1, 1) >= 0) i = CALL(Cpu_PickSummonToAttack, TURN_OF, 1);
        else i = CALL(Cpu_ForecastBattles, TURN_OF) ? CALL(Cpu_PickSummonToAttack, TURN_OF, 0) : -1;
        if (i == -1) i = CALL(Cpu_PickSummonToAttack, TURN_OF, -1);
        if (i >= 0 && !CALL(Cpu_Summon, TURN_OF, i, 0)) return 0;
        break;
    case 1:
        if (CALL(Cpu_ForecastBattles, TURN_OF)) return 1;
        GAME_VAR(uint16_t, Cpu_MainStep) &= 0xff;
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
        i = CALL(Cpu_PickSummon, TURN_OF);
        if (i < 0 || CALL(Cpu_PickSummonPosition, TURN_OF, ID(Player_Hand + TURN_OF * SIDE + i * 4), 0, 0)) return 1;
        if (CALL(Cpu_Summon, TURN_OF, i, 0)) NEXT_IS(1);
        return 0;
    default: return 1;
    }
    GAME_VAR(uint8_t, Cpu_SubStep)++;
    return 0;
}
