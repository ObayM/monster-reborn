#include "../decomp.h"

/* The first program runs on this thread, later ones get their own. */
GAME_FN(0x493a40, THISCALL, uint32_t, WinApp_Start, (uint8_t *self)) {
    uint32_t owner = (uint32_t)WinApp_Main;
    uint8_t *sub = self + 4;
    if (owner == 0) {
        WinApp_Main = (WinApp *)((uint32_t)self);
        return CALL_THIS(((uint32_t *)*(uint32_t *)sub)[3], sub);
    }
    if ((uint32_t)self == owner) {
        return CALL_THIS(((uint32_t *)*(uint32_t *)sub)[3], sub);
    }
    *(volatile int32_t *)(self + 0x88) = -1;
    if (CALL_THIS(((uint32_t *)*(uint32_t *)sub)[1], sub) != 0) {
        return 1;
    }
    while (*(volatile uint8_t *)(self + 0x84) == 0 && *(volatile int32_t *)(self + 0x88) < 0) {
        WIN32(Sleep, 100);
    }
    return 0;
}
