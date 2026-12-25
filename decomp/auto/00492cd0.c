#include "../types/std.h"

/* releases one reference counted byte stored just before a string buffer, freeing it at zero/0xff */
GAME_FN(0x492cd0, STDCALL, uint32_t, String_ReleaseRef, (uint32_t a1, uint8_t *text, uint32_t a3, uint32_t a4)) {
    Text_Release(text);
    return 0;
}
