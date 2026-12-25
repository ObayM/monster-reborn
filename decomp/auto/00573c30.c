#include "../cards.h"

/* Records how a monster was summoned, and lets it act again if it came during its own battle phase */
GAME_FN(0x573c30, CDECLCALL, void, Command_MarkSummoned, (void)) {
    uint32_t player = (Event_Current & 0xffff) >> 15;
    uint32_t place = Event_Arg1;
    uint32_t side = player & 1;
    uint32_t side_offset = side * 0xd44;
    uint32_t off = place * 0x90 + side_offset;
    uint32_t how = GAME_VAR(uint8_t, ADDR(Event_Arg2));
    uint32_t word;

    /* bit 0 of how: summoned properly, so it may be brought back from the graveyard */
    if (how & 1) {
        word = FIELD(uint32_t, (void *)ADDR(Place_Card), off);
        word |= 0x4000;
        FIELD(uint32_t, (void *)ADDR(Place_Card), off) = word;
    }
    /* bit 2 of how: a special summon, otherwise it was the turn's normal summon */
    word = FIELD(uint32_t, (void *)ADDR(Place_State), off);
    if (GAME_VAR(uint8_t, ADDR(Event_Arg2)) & 4)
        word |= 8;
    else
        word |= 0x10000;
    FIELD(uint32_t, (void *)ADDR(Place_State), off) = word;

    CALL(Place_SetFlag, player, place, 1, 0);

    /* the phase sits in bits 1 to 3 of Duel_Phase: if it came in its own battle phase,
     * it counts as not having attacked yet */
    uint32_t phase = Duel_Phase;
    if ((phase & 0xe) == (PHASE_BATTLE << 1) && player == (phase & 1)) {
        uint16_t clear = (uint16_t)~(1u << (place & 31));
        FIELD(uint16_t, (void *)ADDR(Player_Attacked), side_offset) &= clear;
    }
    END_COMMAND();
}
