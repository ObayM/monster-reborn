#include "../types/net.h"

/* carries out the next event of the list, one step per call; over the network the ones the other
 * computer sent are run first */
GAME_FN(0x5b9ca0, CDECLCALL, uint32_t, Event_RunNext, (void)) {
    uint16_t menu;
    uint32_t state;

    if (DUEL.phase.over_net && NET.event_came) {
        guest_shift(4);   /* a jmp */
        return CALL(Event_RunReceived);
    }

    menu = Menu_Serial;
    state = (uint32_t)menu >> 8;
    if (state == 0) {
        if (Event_Count == 0)
            return 0;
        guest_shift(-4);
        CALL(MemCopy, ADDR(Event_Current), ADDR(Event_List), 8);
        Event_Count = (uint16_t)(Event_Count - 1);
        if (Event_Count != 0) {
            uint32_t from = ADDR(Event_List);
            int i = 0;
            guest_shift(-4);
            do {
                CALL(MemCopy, from, from + 8, 8);
                i++;
                from += 8;
            } while (i < (int32_t)(GAME_VAR(uint32_t, ADDR(Event_Count)) & 0xffff));
            guest_shift(4);
        }
        guest_shift(4);
        Pending_Questions |= 0x100;         /* NET.event_done */
        Command_State |= 0x4000;            /* EVENTS.is_busy */
        if (Duel_Phase & 0x10) {            /* DUEL.phase.over_net */
            CALL(Net_Send, NET_EVENT, ADDR(Event_Current), 8);
            Pending_Questions &= 0xfffffeff;
        }
        Command_State &= 0xffffc000;        /* step and counter back to 0 */
        Menu_Serial = (uint16_t)(((Menu_Serial & 0xff00) + 0x100) ^ (Menu_Serial & 0xff));
        menu = Menu_Serial;
        state = 1;
    } else if (state != 1) {
        if (state != 2)
            return 0;
    }

    if (state != 2) {
        CALL(Event_RunHandler);
        if (Command_State & 0x4000)
            return 1;
        Menu_Serial = (uint16_t)(((Menu_Serial & 0xff00) + 0x100) ^ (Menu_Serial & 0xff));
        menu = Menu_Serial;
    }

    if ((Pending_Questions & 0x100) == 0)
        return 1;
    Menu_Serial = (uint16_t)(menu & 0xff);
    if (Event_Count != 0)
        return 1;
    if ((GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 0x180) != 0x80)     /* not a replay */
        return 0;
    if (Command_State & 0x4000)
        return 0;
    CALL(Event_ReadReplay, 0);
    return 1;
}
