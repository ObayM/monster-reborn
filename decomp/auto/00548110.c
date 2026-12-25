#include "../decomp.h"

/* the global pad list starts out empty and unowned */
GAME_FN(0x548110, CDECLCALL, void, PadListRef_ConstructGlobal, (void)) {
    Pad_ListOwned = 0;
    Pad_List = 0;
}
