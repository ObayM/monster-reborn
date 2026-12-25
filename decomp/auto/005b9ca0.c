#include "../decomp.h"

GAME_FN(0x5b9ca0, CDECLCALL, uint32_t, Event_RunNext, (void)) {
    uint16_t w;
    uint32_t st;

    if ((Duel_Phase & 0x10) && (Pending_Questions & 0x80)) {
        guest_shift(4);   /* a jmp */
        return CALL(Event_RunReceived);
    }
    w = Menu_Serial;
    st = (uint32_t)w >> 8;
    if (st == 0) {
        int i;
        uint32_t ecx, edx;
        uint8_t al;
        if (Event_Count == 0) return 0;
        guest_shift(-4);
        CALL(MemCopy, ADDR(Event_Current), ADDR(Event_List), 8);
        Event_Count = (uint16_t)(Event_Count - 1);
        i = 0;
        if (Event_Count != 0) {
            uint32_t p = ADDR(Event_List);
            guest_shift(-4);
            do {
                CALL(MemCopy, p, p + 8, 8);
                i++;
                p += 8;
            } while (i < (int32_t)(GAME_VAR(uint32_t, ADDR(Event_Count)) & 0xffff));
            guest_shift(4);
        }
        guest_shift(4);
        edx = Pending_Questions;
        ecx = Command_State;
        al = Duel_Phase;
        edx |= 0x100;
        ecx |= 0x4000;
        Pending_Questions = edx;
        Command_State = ecx;
        if (al & 0x10) {
            CALL(Net_Send, 0xf041, ADDR(Event_Current), 8);
            Pending_Questions = Pending_Questions & 0xfffffeffu;
        }
        {
            uint32_t d = Menu_Serial;
            uint32_t a = GAME_VAR(uint8_t, ADDR(Menu_Serial));
            uint32_t c = Command_State;
            d = (d & 0xff00) + 0x100;
            a &= 0xff;
            c &= 0xffffc000u;
            d ^= a;
            Command_State = c;
            Menu_Serial = (uint16_t)d;
            w = (uint16_t)d;
        }
        st = 1;
    } else if (st != 1) {
        if (st != 2) return 0;
    }
    if (st != 2) {
        CALL(Event_RunHandler);
        if (Command_State & 0x4000) return 1;
        {
            uint32_t a = Menu_Serial;
            uint32_t c = GAME_VAR(uint8_t, ADDR(Menu_Serial));
            a = (a & 0xff00) + 0x100;
            a ^= (c & 0xff);
            Menu_Serial = (uint16_t)a;
            w = (uint16_t)a;
        }
    }
    if ((Pending_Questions & 0x100) == 0) return 1;
    Menu_Serial = (uint16_t)(w & 0xff);
    if (Event_Count != 0) return 1;
    if ((GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 0x180) != 0x80) return 0;
    if (Command_State & 0x4000) return 0;
    CALL(Event_ReadReplay, 0);
    return 1;
}
