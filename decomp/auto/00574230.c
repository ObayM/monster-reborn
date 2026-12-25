#include "../cards.h"

/* clears what only counts for one turn: the flags of all cards on the table and in the piles */
GAME_FN(0x574230, CDECLCALL, uint32_t, Command_574230, (void))
{
    CALL(sub_403ec0, PLAYER);
    for (uint32_t player = 0; player < 2; player++) for (uint32_t i = 0; i < 12; i++) FIELD(uint32_t, PLACE(player, i), 0x8c) &= 0xffff;
    GAME_VAR(uint32_t, Duel_Flags) &= 0xffff;
    for (uint32_t player = 0; player < 2; player++) {
        uint32_t side = player * SIDE, *pile;
        pile = (uint32_t *)(Player_Hand + side); for (int i = 0; i < GAME_VAR(uint8_t, Player_HandCount + side); i++) pile[i] &= ~0xe00000u;
        pile = (uint32_t *)(Player_Deck + side); for (int i = 0; i < GAME_VAR(uint8_t, Player_DeckCount + side); i++) pile[i] &= ~0xe00000u;
        pile = (uint32_t *)(Player_Fusion + side); for (int i = 0; i < GAME_VAR(uint8_t, Player_FusionCount + side); i++) pile[i] &= ~0xe00000u;
        pile = (uint32_t *)(Player_Grave + side); for (int i = 0; i < GAME_VAR(uint8_t, Player_GraveCount + side); i++) pile[i] &= ~0xe00000u;
        pile = (uint32_t *)(Player_Banished + side); for (int i = 0; i < GAME_VAR(uint8_t, Player_BanishedCount + side); i++) pile[i] &= ~0xe00000u;
    }
    CALL(sub_56aea0);
    return END_COMMAND();
}
