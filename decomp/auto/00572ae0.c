#include "../cards.h"

/* a card from the graveyard goes to its owner's hand, or to the fusion deck if it is a fusion monster */
GAME_FN(0x572ae0, CDECLCALL, uint32_t, Command_GraveToHand, (void))
{
    uint32_t card = card_arg(1);
    uint32_t player = PLAYER;
    uint32_t step = STEP;

    if (step > 1) {
        CALL(Card_ForgetHistory, &card);
        CALL_CDECL((uint16_t)CALL(Card_Frame, MOVING & 0xfff) == 2 ? AT_Fusion_AddCard : AT_Hand_AddCard, player, &card);
        return END_COMMAND();
    }

    if (!step) NEXT_STEP();
    CALL(Grave_RemoveCard, player, &card);
    CALL(Card_Copy, &MOVING, &card);

    uint32_t owner = MOVING >> 12 & 1;
    uint16_t to = PILE_SPOT(owner, PLACE_HAND, PLAYER_OF(player)->hand_count);
    if ((uint16_t)CALL(Card_Frame, MOVING & 0xfff) == 2) to = owner | 0x58;
    show_move(MOVING, player | 0x805c, to);
    return NEXT_STEP();
}
