#include "../decomp.h"

/* finds the first table entry whose high byte matches param and stores its index in a global; 0xffff if none */
GAME_FN(0x40ccb0, CDECLCALL, void, FindEntryByHighByte_40ccb0, (uint32_t param)) {
    int32_t count = (int32_t)(GAME_VAR(uint32_t, Selection_Count) & 0xffff);
    int32_t i = 0;
    if (count > 0) {
        uint32_t addr = Selection_Marks;
        do {
            uint32_t entry = (uint32_t)GAME_VAR(uint16_t, addr);
            if (param == (entry >> 8)) {
                GAME_VAR(uint16_t, Selection_Picked) = (uint16_t)i;
                return;
            }
            i = i + 1;
            addr = addr + 2;
        } while (i < count);
    }
    GAME_VAR(uint16_t, Selection_Picked) = 0xffff;
}
