#include "../cards.h"

/* clears what only counts for one turn: the flags of all cards on the table and in the piles */
GAME_FN(0x574230, CDECLCALL, uint32_t, Command_574230, (void))
{
    CALL_CDECL(0x403ec0, PLAYER);
    for (uint32_t player = 0; player < 2; player++) for (uint32_t i = 0; i < 12; i++) FIELD(uint32_t, PLACE(player, i), 0x8c) &= 0xffff;
    GAME_VAR(uint32_t, 0xa577ec) &= 0xffff;
    for (uint32_t player = 0; player < 2; player++) {
        uint32_t side = player * SIDE, *pile;
        pile = (uint32_t *)(0xa56434 + side); for (int i = 0; i < GAME_VAR(uint8_t, 0xa55d68 + side); i++) pile[i] &= ~0xe00000u;
        pile = (uint32_t *)(0xa56574 + side); for (int i = 0; i < GAME_VAR(uint8_t, 0xa55d69 + side); i++) pile[i] &= ~0xe00000u;
        pile = (uint32_t *)(0xa566b4 + side); for (int i = 0; i < GAME_VAR(uint8_t, 0xa55d6b + side); i++) pile[i] &= ~0xe00000u;
        pile = (uint32_t *)(0xa566f0 + side); for (int i = 0; i < GAME_VAR(uint8_t, 0xa55d6a + side); i++) pile[i] &= ~0xe00000u;
        pile = (uint32_t *)(0xa5686c + side); for (int i = 0; i < GAME_VAR(uint8_t, 0xa55d6c + side); i++) pile[i] &= ~0xe00000u;
    }
    CALL_CDECL(0x56aea0);
    return END_COMMAND();
}
