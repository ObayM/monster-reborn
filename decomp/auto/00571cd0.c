#include "../cards.h"

/* adds to a place's value, or sets it from zero when arg 3 is set */
GAME_FN(0x571cd0, CDECLCALL, uint32_t, Command_SetValue, (void))
{
    uint32_t place = GAME_VAR(uint8_t, ADDR(Event_Arg1));
    uint16_t *value = &PLACE_OF(PLAYER, place)->value;
    *value = (ARG(3) ? *value : 0) + ARG(2);
    return END_COMMAND();
}
