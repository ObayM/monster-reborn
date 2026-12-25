#include "../types/std.h"

/* forwards an argument to two virtual methods, each reading the vtable afresh */
GAME_FN(0x44c6e0, THISCALL, uint32_t, Screen_CallBothHooks, (void *screen, uint32_t arg)) {
    VCALL(screen, 0x04, arg);
    return VCALL(screen, 0x08, arg);
}
