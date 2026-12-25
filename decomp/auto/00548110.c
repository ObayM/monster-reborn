#include "../decomp.h"

/* clears a byte flag and a 32-bit counter/handle */
GAME_FN(0x548110, CDECLCALL, void, PadListRef_ConstructGlobal, (void)) {
    Pad_ListOwned = 0;
    Pad_List = 0;
}
