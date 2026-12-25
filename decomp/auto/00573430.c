#include "../decomp.h"

/* takes a card out of a player's list and shows it moving, in three steps kept in the low 7 bits of Command_State */
GAME_FN(0x573430, CDECLCALL, void, Command_573430, (void)) {
#define STATE GAME_VAR(uint32_t, Command_State)
#define CARD GAME_VAR(uint32_t, Card_Moving)
    uint32_t side = GAME_VAR(uint16_t, Event_Current) >> 15, place = GAME_VAR(uint16_t, Event_Arg1), flags = GAME_VAR(uint16_t, Event_Arg3);
    if (GAME_VAR(uint16_t, Event_Arg2) == 0) return;
    switch (STATE & 0x7f) {
    case 0:
        STATE ^= ((STATE + 1) ^ STATE) & 0x7f;
        break;
    case 1: {
        uint32_t *slot = (uint32_t *)(Player_Hand + side * 0xd44 + place * 4);
        uint16_t how[2];
        CALL(Card_Copy, 0xa558b0, slot);
        *slot &= 0xfffff000;
        how[0] = (CARD >> 12 & 1) | 0x805e;
        how[1] = (place & 0xff) << 6 | side | 0x8016;
        CALL(Command_ShowCardMove, CARD & 0xfff, &how[1], &how[0]);
        STATE ^= ((STATE + 1) ^ STATE) & 0x7f;
        break;
    }
    case 2:
        if (CALL(List_AnyPredicateTrue_44ba10) != 0) return;
        if (GAME_VAR(uint16_t, Event_Arg2) != 0) CALL(List_RemoveEmpty, side);
        if (flags & 0x10) CARD = (CARD & 0xffefffff) | 0x80000;
        if (flags & 0x20) CARD = (CARD & 0xfff7ffff) | 0x100000;
        if (flags & 1) CARD |= 0x400000;
        CALL(Banished_AddCard, 0xa558b0, 0);
        STATE &= ~0x4000u;
        break;
    }
}
