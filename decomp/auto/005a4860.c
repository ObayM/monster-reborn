#include "../types/duel.h"

/* steps the phase list on to its next entry, keeping the rest of the word */
static void List_NextStep(void) {
    uint32_t state = Duel_ListState;
    GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^= (uint16_t)((((state & 0xff00) + 0x100) ^ state) & 0x7f00);
}

/* queues Destiny Board's effect if it lies face up in the other player's spell and trap zone */
GAME_FN(0x5a4860, CDECLCALL, uint32_t, EndPhase_DestinyBoard, (int32_t player)) {
    uint32_t opponent = 1 - (uint32_t)player;
    while ((Duel_ListState & 0x7f00) < 0x500) {
        uint32_t slot = PLACE_SPELL + ((Duel_ListState >> 8) & 0x7f);
        Place *place = PLACE_OF(opponent, slot);
        uint32_t id = place->card.id;
        if (CALL(Place_HasActive, opponent, slot, KIND_DESTINY_BOARD) && (int32_t)CALL(Field_FindFreeSpellZone, opponent) >= 0) {
            CALL(Effect_Queue, ((slot & 0x1f) | (opponent << 15) | 0x820) << 16 | id,
                 Card_Serial(place->card.word), 0);
            List_NextStep();
            return 0;
        }
        List_NextStep();
    }
    return 1;
}
