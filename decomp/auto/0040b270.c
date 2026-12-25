#include "../decomp.h"

/* per-cell tick: advances a 2-state machine on the cell at (row,col), spawning an entry once */
GAME_FN(0x40b270, CDECLCALL, void, Command_AddCardCounter, (void)) {
    uint32_t v = Event_Current;
    uint32_t row = (v & 0xffff) >> 15;   /* 0 or 1 */
    uint32_t col = (v >> 16) & 0xffff;
    uint32_t cnt = Event_Arg2 & 0xffff;
    uint32_t idx = row * 0xd44 + col * 0x90;

    if ((*(uint32_t *)((uint8_t *)ADDR(Place_Card) + idx) & 0xfff) == 0) {
        Command_State = Command_State & 0xffffbfff;
        return;
    }

    uint32_t state = Command_State;
    if ((state & 0x7f) == 0) {
        uint32_t entry = CALL(CardViews_Get, row, col, 0);
        if (entry != 0) {
            uint32_t w = *(uint16_t *)((uint8_t *)ADDR(Place_Flags) + idx);
            uint32_t n = ((w >> 2) & 0xf) + cnt;
            if (n > 0xf) n = 0xf;
            n &= 0xf;
            *(uint16_t *)((uint8_t *)ADDR(Place_Flags) + idx) = (uint16_t)((n << 2) | (w & 0xffc3));
            *(uint32_t *)((uint8_t *)(uintptr_t)entry + 0x18) = 3;
            *(uint32_t *)((uint8_t *)(uintptr_t)entry + 0x1c) = 0x200;
        }
        uint32_t e = Command_State;
        uint32_t ecx = (e + 1) ^ e;
        ecx &= 0x7f;
        e ^= ecx;
        Command_State = e;
    } else if ((state & 0x7f) == 1) {
        uint32_t r = CALL(CardViews_AnyMoving, Duel_CardViews);
        if ((r & 0xff) != 0) return;
        Command_State = Command_State & 0xffffbfff;
    }
}
