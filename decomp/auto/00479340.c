#include "../decomp.h"

GAME_FN(0x479340, STDCALL, void, Vector_FillPanelRefs, (uint32_t ptr, uint32_t count, uint32_t arg)) {
    if (count == 0) {
        return;
    }
    do {
        CALL(SharedRef_CopyPanel, ptr, arg);
        ptr += 0x10;
        count--;
    } while (count != 0);
}
