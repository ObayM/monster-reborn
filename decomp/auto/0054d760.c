#include "../decomp.h"

/* factory: if a global override object exists call its vtable[0], else create an object depending on sub_4946e0() result (2 -> 0xc bytes, 3 -> 0x80 bytes) */
GAME_FN(0x54d760, CDECLCALL, uint32_t, sub_54d760, (void)) {
    uint32_t *obj = GAME_VAR(uint32_t *, 0xa52ea4);
    uint32_t kind;
    uint32_t mem;
    if (obj != NULL) {
        return CALL_THIS(((uint32_t *)obj[0])[0], obj);
    }
    kind = CALL_CDECL(0x4946e0);
    if (kind == 2) {
        mem = CALL_CDECL(0x54a1d0, 0xc);
        if (mem != 0) {
            return CALL_THIS(0x496760, mem);
        }
    } else if (kind == 3) {
        mem = CALL_CDECL(0x54a1d0, 0x80);
        if (mem != 0) {
            return CALL_THIS(0x4a9cc0, mem);
        }
    }
    return 0;
}
