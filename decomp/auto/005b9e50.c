#include "../types/duel.h"

/* wipes every duel variable and deals fresh decks for both players */
GAME_FN(0x5b9e50, CDECLCALL, uint32_t, Duel_Reset, (void)) {
    CALL(MemZero, ADDR(DUEL), sizeof(DUEL));
    CALL(MemZero, ADDR(Cursor_WasMoved), 0x34);
    CALL(MemZero, ADDR(Selection_Reason), 0x308);
    CALL(MemZero, ADDR(Dialog_Answer), 2);
    CALL(MemZero, ADDR(Event_Current), 0x814);
    CALL(MemZero, ADDR(Summon_Target), 0x14);
    CALL(MemZero, ADDR(Waiting_Effects), 0x48c);
    CALL(MemZero, ADDR(Battle_State), 0x14c);
    CALL(MemZero, ADDR(Cpu_MainStep), 0x5b4);
    if (CALL(Duel_IsNetGame) == 0) {
        CALL(MemZero, ADDR(Net_Message), 0x33c);
    } else {
        Duel_Phase |= 0x10;
    }
    CALL(Deck_PutAllCards, 0);
    CALL(Deck_PutAllCards, 1);
    CALL(Deck_Shuffle, (GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 3) & 1, 8);
    CALL(Deck_Shuffle, 1 - ((GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 3) & 1), 8);
    Player_LifePoints = 8000;
    Player1_LifePoints = 8000;
    return 1;
}
