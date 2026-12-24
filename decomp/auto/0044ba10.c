#include "../decomp.h"

/* checks whether any entry in the global list has a virtual predicate returning true */
GAME_FN(0x44ba10, CDECLCALL, uint32_t, List_AnyPredicateTrue_44ba10, (void)) {
    uint32_t base = GAME_VAR(uint32_t, 0x5f3280);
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
