#include "../decomp.h"

/* checks whether the object in slot idx of the table at 0xa5388c returns true from vtable[7]; returns 1 if it does not, 0 if it does or idx < 0 */
GAME_FN(0x5c0a40, CDECLCALL, uint32_t, sub_5c0a40, (uint32_t param_1)) {
    int32_t idx = (int32_t)CALL(Handle_GetIndex, param_1);
    uint32_t r = (uint32_t)idx;
    if (idx < 0) {
        return r & ~0xffu;
    }
    int32_t off = idx * 0x18;
    int32_t i = 0;
    do {
        uint32_t base = GAME_VAR(uint32_t, 0xa5388c);
        uint32_t *obj = (uint32_t *)FIELD(uint32_t, base + off, 4);
        uint32_t *vtbl = (uint32_t *)obj[0];
        r = CALL_THIS(vtbl[7], obj);
        if ((r & 0xff) != 0) {
            return r & ~0xffu;
        }
        i++;
        off += 0x18;
    } while (i < 1);
    return (r & ~0xffu) | 1;
}
