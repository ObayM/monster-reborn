#include "../cards.h"

GAME_FN(0x573430, CDECLCALL, void, Command_HandToBanished, (void)) {
    uint32_t player = PLAYER, index = Event_Arg1, flags = Event_Arg3;
    if (GAME_VAR(uint16_t, ADDR(Event_Arg2)) == 0) return;
    switch (Command_State & 0x7f) {
    case 0:
        Command_State = ((Command_State + 1) & 0x7f) | (Command_State & 0xffffff80);
        break;
    case 1: {
        uint32_t *slot = (uint32_t *)(ADDR(Player_Hand) + player * 0xd44 + index * 4);
        uint16_t how[2];
        CALL(Card_Copy, &Moving_Card, slot);
        *slot &= 0xfffff000;
        how[0] = (Moving_Card >> 12 & 1) | 0x805e;
        how[1] = (index & 0xff) << 6 | player | 0x8016;
        CALL(Command_ShowCardMove, Moving_Card & 0xfff, &how[1], &how[0]);
        Command_State = ((Command_State + 1) & 0x7f) | (Command_State & 0xffffff80);
        break;
    }
    case 2:
        if (CALL(DuelField_IsBusy) != 0) return;
        if (GAME_VAR(uint16_t, ADDR(Event_Arg2)) != 0) CALL(Hand_CloseGaps, player);
        if (flags & 0x10) Moving_Card = (Moving_Card & 0xffefffff) | 0x80000;
        if (flags & 0x20) Moving_Card = (Moving_Card & 0xfff7ffff) | 0x100000;
        if (flags & 1) Moving_Card |= 0x400000;
        CALL(Banished_AddCard, &Moving_Card, 0);
        END_COMMAND();
        break;
    }
}
