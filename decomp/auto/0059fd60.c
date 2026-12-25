#include "../types/duel.h"

/* the menu word with do_step one further */
#define CURSOR_WITH_NEXT_DO_STEP(menu) (((GAME_VAR(uint32_t, ADDR(Menu_Cursor)) & 0xff00) + 0x100) ^ (menu)->step)

/* does the menu's activate action: puts the card down first when it comes from the hand, then queues its effect */
GAME_FN(0x59fd60, CDECLCALL, void, Menu_DoActivate, (uint32_t use, uint32_t in_response, uint32_t can_data))
{
    Menu *menu = &DUEL.menu;

    switch (menu->do_step) {
    case 0: {
        uint32_t zone = CALL(Hand_ActivateSpell, menu->player, menu->index, use) & 0xff;
        uint32_t index = menu->index;
        uint32_t next = CURSOR_WITH_NEXT_DO_STEP(menu);
        Menu_Index = zone << 8 | index;     /* menu->zone */
        Menu_Cursor = next;
        return;
    }
    case 1:
        Menu_Cursor = CURSOR_WITH_NEXT_DO_STEP(menu);
        return;
    }

    if (use != 0) {
        uint32_t serial = menu->serial;
        uint32_t desc = (uint32_t)menu->player << 31 | (menu->zone & 0x1f) << 16 | menu->card;
        if (in_response != 0)
            CALL(Chain_AddInResponse, desc, serial, can_data, 1);
        else if (can_data != 0)
            CALL(Effect_QueueInResponse, desc, serial, 1);
        else
            CALL(Effect_QueueAlways, desc, serial);
    }
    menu->is_picked = 0;
}
