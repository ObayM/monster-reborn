#include "../types/sound.h"

/* tail-dispatches the virtual unload slot, forwarding ECX, EDX and the stack argument */
GAME_FN(0x55e070, FASTCALL, uint32_t, Sound_CallUnload, (Sound *self, uint32_t edx_arg, uint32_t stack_arg)) {
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, self, 0), SOUND_UNLOAD);
    return CALL_FAST(fn, self, edx_arg, stack_arg);
}
