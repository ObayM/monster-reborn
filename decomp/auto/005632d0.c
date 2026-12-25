#include "../types/text_layout.h"

GAME_FN(0x5632d0, THISCALL, uint32_t, Text_Delete, (TextLayout *layout, uint32_t flags)) {
    CALL(Text_Destroy, layout);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, layout);
    }
    return (uint32_t)layout;
}
