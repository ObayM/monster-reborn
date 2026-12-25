#include "../decomp.h"

/* releases the owned pad list once, guarded by bit 1 of the shared init flag */
GAME_FN(0x548130, CDECLCALL, void, PadListRef_StaticDestruct, (void)) {
    uint8_t flags = Pad_StaticInitFlags;
    if ((flags & 2) == 0) {
        Pad_StaticInitFlags = (uint8_t)(flags | 2);
        if (Pad_ListOwned != 0) {
            uint32_t obj = Pad_List;
            if (obj != 0) {
                uint32_t vtbl = *(uint32_t *)obj;
                CALL_THIS(*(uint32_t *)vtbl, obj, 1);
            }
        }
    }
}
