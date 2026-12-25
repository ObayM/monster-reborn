#include "../cards.h"

GAME_FN(0x574230, CDECLCALL, uint32_t, Command_ClearTurnFlags, (void))
{
    CALL(Duel_PlayTurnCue, PLAYER);
    for (uint32_t player = 0; player < 2; player++) for (uint32_t i = 0; i < 12; i++) FIELD(uint32_t, PLACE(player, i), 0x8c) &= 0xffff;
    Duel_Flags &= 0xffff;
    for (uint32_t player = 0; player < 2; player++) {
        uint32_t side = player * SIDE, *pile;
        pile = (uint32_t *)(ADDR(Player_Hand) + side); for (int i = 0; i < GAME_VAR(uint8_t, ADDR(Player_HandCount) + side); i++) pile[i] &= ~0xe00000u;
        pile = (uint32_t *)(ADDR(Player_Deck) + side); for (int i = 0; i < GAME_VAR(uint8_t, ADDR(Player_DeckCount) + side); i++) pile[i] &= ~0xe00000u;
        pile = (uint32_t *)(ADDR(Player_Fusion) + side); for (int i = 0; i < GAME_VAR(uint8_t, ADDR(Player_FusionCount) + side); i++) pile[i] &= ~0xe00000u;
        pile = (uint32_t *)(ADDR(Player_Grave) + side); for (int i = 0; i < GAME_VAR(uint8_t, ADDR(Player_GraveCount) + side); i++) pile[i] &= ~0xe00000u;
        pile = (uint32_t *)(ADDR(Player_Banished) + side); for (int i = 0; i < GAME_VAR(uint8_t, ADDR(Player_BanishedCount) + side); i++) pile[i] &= ~0xe00000u;
    }
    CALL(Field_CountDownMarks);
    return END_COMMAND();
}
