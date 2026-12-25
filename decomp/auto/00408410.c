#include "../types/duel.h"

/* a player's life points run out */
GAME_FN(0x408410, CDECLCALL, uint32_t, Command_ZeroLife, (void)) {
    uint32_t player = (Event_Current & 0xffff) >> 15;

    void *display = (void *)((uint32_t)DuelField_Instance + player * 0x40 + 0xe68);
    PLAYER_OF(player)->life = 0;
    uint32_t result = CALL(LifeDisplay_SetLife, display, 0);

    uint32_t state = Command_State;
    SEATS.word |= 0x240;
    state &= ~0x4000u;
    Command_State = state;
    return result;
}
