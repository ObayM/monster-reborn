#include "../types/events.h"

/* remembers which card the tutorial should point at, and ends the command */
GAME_FN(0x40ba60, THISCALL, uint32_t, Command_SetTutorialTarget, (uint32_t event_word)) {
    uint8_t *view = (uint8_t *)FIELD(uint32_t, DuelField_Instance, 0x133c);
    uint32_t place = GAME_VAR(uint8_t, ADDR(Event_Arg2)) & 0x1f;
    uint32_t index = GAME_VAR(uint8_t, ADDR(Event_Arg3));
    uint32_t player = EVENTS.current.player;
    uint32_t spot = (event_word & 0xc000) | player;

    FIELD(uint32_t, view, 0x18) = Event_Arg1;
    FIELD(uint16_t, view, 0x10) = (uint16_t)(((index << 6) + place * 2) | spot);

    uint32_t state = Command_State & ~0x4000u;
    Command_State = state;
    return state;
}
