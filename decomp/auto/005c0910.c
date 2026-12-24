#include "../decomp.h"

/* Checks all active entries of a global list against a key via callback 0x5c0a90 */
GAME_FN(0x5c0910, CDECLCALL, uint32_t, List_ValidateAgainstKey_5c0910, (int32_t *arg)) {
    uint32_t count = CALL_CDECL(0x5c09f0);
    if ((int32_t)count <= 0) {
        return (count & 0xffffff00u) | 1u;
    }

    uint32_t idx = 0;
    uint32_t off = 0;
    do {
        uint32_t elem = GAME_VAR(uint32_t, 0xa5388c) + off;
        uint32_t obj = *(uint32_t *)(elem + 4);
        uint32_t *vtable = *(uint32_t **)obj;

        uint32_t vret = CALL_THIS(vtable[7], (void *)obj);
        if ((vret & 0xffu) != 0 && *(uint32_t *)(elem + 8) == 1) {
            int32_t local;
            local = (int32_t)elem;
            uint32_t r = CALL_CDECL(0x5c0a90, &local, arg);
            if ((r & 0xffu) == 0) {
                return r & 0xffffff00u;
            }
        }

        idx++;
        off += 0x18;
        count = CALL_CDECL(0x5c09f0);
    } while ((int32_t)idx < (int32_t)count);

    return (count & 0xffffff00u) | 1u;
}
