#include "../decomp.h"

/* Clears the running flag and sets the event. */
GAME_FN(0x565070, THISCALL, uint32_t, Thread_AskToStop, (char *self)) {
    self[5] = 0;
    return WIN32(SetEvent, *(uint32_t *)(self + 0xc));
}
