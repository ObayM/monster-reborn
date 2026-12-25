#include "../types/std.h"

/* fills count fresh shared references, all pointing at the same object */
GAME_FN(0x40c890, STDCALL, void, SharedRef_FillEffect, (SharedRef *node, uint32_t count, uint32_t obj)) {
    for (uint32_t i = count; i != 0; i--) {
        CALL(SharedRef_CopyEffect, node, obj);
        node += 1;
    }
}
