#include "../decomp.h"

/* True if any overlay on the duel screen says so. */
GAME_FN(0x44ba10, CDECLCALL, uint32_t, DuelField_IsBusy, (void)) {
    uint32_t base = (uint32_t)DuelField_Instance;
    uint32_t cur = *(uint32_t *)(base + 0x132c);

    while (cur != *(uint32_t *)(base + 0x1330)) {
        uint32_t obj = *(uint32_t *)(cur + 4);
        uint32_t vtbl = *(uint32_t *)obj;
        if ((CALL_THIS(*(uint32_t *)(vtbl + 4), obj) & 0xff) != 0) {
            return 1;
        }
        cur += 0x10;
    }
    return 0;
}
