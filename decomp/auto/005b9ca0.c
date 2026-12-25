#include "../decomp.h"

GAME_FN(0x5b9ca0, CDECLCALL, uint32_t, Event_RunNext, (void)) {
    uint16_t w;
    uint32_t st;

    if ((GAME_VAR(uint8_t, Duel_Phase) & 0x10) && (GAME_VAR(uint32_t, Pending_Questions) & 0x80)) {
        guest_shift(4);   /* a jmp */
        return CALL(Event_RunReceived);
    }
    w = GAME_VAR(uint16_t, Menu_Serial);
    st = (uint32_t)w >> 8;
    if (st == 0) {
        int i;
        uint32_t ecx, edx;
        uint8_t al;
        if (GAME_VAR(uint16_t, Event_Count) == 0) return 0;
        guest_shift(-4);
        CALL(MemCopy, 0xa550a0, 0xa550a8, 8);
        GAME_VAR(uint16_t, Event_Count) = (uint16_t)(GAME_VAR(uint16_t, Event_Count) - 1);
        i = 0;
        if (GAME_VAR(uint16_t, Event_Count) != 0) {
            uint32_t p = Event_List;
            guest_shift(-4);
            do {
                CALL(MemCopy, p, p + 8, 8);
                i++;
                p += 8;
            } while (i < (int32_t)(GAME_VAR(uint32_t, Event_Count) & 0xffff));
            guest_shift(4);
        }
        guest_shift(4);
        edx = GAME_VAR(uint32_t, Pending_Questions);
        ecx = GAME_VAR(uint32_t, Command_State);
        al = GAME_VAR(uint8_t, Duel_Phase);
        edx |= 0x100;
        ecx |= 0x4000;
        GAME_VAR(uint32_t, Pending_Questions) = edx;
        GAME_VAR(uint32_t, Command_State) = ecx;
        if (al & 0x10) {
            CALL(Net_Send, 0xf041, 0xa550a0, 8);
            GAME_VAR(uint32_t, Pending_Questions) = GAME_VAR(uint32_t, Pending_Questions) & 0xfffffeffu;
        }
        {
            uint32_t d = GAME_VAR(uint16_t, Menu_Serial);
            uint32_t a = GAME_VAR(uint8_t, Menu_Serial);
            uint32_t c = GAME_VAR(uint32_t, Command_State);
            d = (d & 0xff00) + 0x100;
            a &= 0xff;
            c &= 0xffffc000u;
            d ^= a;
            GAME_VAR(uint32_t, Command_State) = c;
            GAME_VAR(uint16_t, Menu_Serial) = (uint16_t)d;
            w = (uint16_t)d;
        }
        st = 1;
    } else if (st != 1) {
        if (st != 2) return 0;
    }
    if (st != 2) {
        CALL(Event_RunHandler);
        if (GAME_VAR(uint32_t, Command_State) & 0x4000) return 1;
        {
            uint32_t a = GAME_VAR(uint16_t, Menu_Serial);
            uint32_t c = GAME_VAR(uint8_t, Menu_Serial);
            a = (a & 0xff00) + 0x100;
            a ^= (c & 0xff);
            GAME_VAR(uint16_t, Menu_Serial) = (uint16_t)a;
            w = (uint16_t)a;
        }
    }
    if ((GAME_VAR(uint32_t, Pending_Questions) & 0x100) == 0) return 1;
    GAME_VAR(uint16_t, Menu_Serial) = (uint16_t)(w & 0xff);
    if (GAME_VAR(uint16_t, Event_Count) != 0) return 1;
    if ((GAME_VAR(uint32_t, Duel_Seats) & 0x180) != 0x80) return 0;
    if (GAME_VAR(uint32_t, Command_State) & 0x4000) return 0;
    CALL(Event_ReadReplay, 0);
    return 1;
}
