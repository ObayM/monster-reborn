#include "../cards.h"

/* takes the battle's numbers off the screen and stops the life displays */
GAME_FN(0x408670, CDECLCALL, uint32_t, Command_ClearBattleDisplay, (void)) {
    uint8_t *displays = (uint8_t *)DuelField_Instance + 0xe68;
    GAME_VAR(uint32_t, ADDR(Battle_DamageRight) - (Battle_State & 1) * 0x10) = 0;
    CALL(LifeDisplay_CancelChange, displays);
    CALL(LifeDisplay_CancelChange, displays + 0x40);
    END_COMMAND();
    return Command_State;
}
