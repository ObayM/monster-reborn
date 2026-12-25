#include "../types/win_app.h"

/* The first program runs on this thread, later ones get their own. */
GAME_FN(0x493a40, THISCALL, uint32_t, WinApp_Start, (WinApp *self)) {
    uint32_t owner = (uint32_t)WinApp_Main;
    uint8_t *thread = (uint8_t *)self + 4;
    if (owner == 0) {
        WinApp_Main = self;
        return VCALL(thread, WINAPP_MAIN_LOOP);
    }
    if (owner == (uint32_t)self) {
        return VCALL(thread, WINAPP_MAIN_LOOP);
    }
    *(volatile int32_t *)&self->result = -1;
    if (VCALL(thread, WINAPP_START) != 0) {
        return 1;
    }
    while (*(volatile uint8_t *)&self->in_main_loop == 0 && *(volatile int32_t *)&self->result < 0) {
        WIN32(Sleep, 100);
    }
    return 0;
}
