#include "../decomp.h"

/* Checks all active entries of a global list against a key via callback Sfx_StartFade */
GAME_FN(0x5c0910, CDECLCALL, uint32_t, Sfx_FadeOutEffectGroup, (int32_t *arg)) {
    uint32_t count = CALL(Sfx_GetCount);
    if ((int32_t)count <= 0) {
        return (count & 0xffffff00u) | 1u;
    }

    uint32_t idx = 0;
    uint32_t off = 0;
    do {
        uint32_t elem = Sfx_Entries + off;
        uint32_t obj = *(uint32_t *)(elem + 4);
        uint32_t *vtable = *(uint32_t **)obj;

        uint32_t vret = CALL_THIS(vtable[7], (void *)obj);
        if ((vret & 0xffu) != 0 && *(uint32_t *)(elem + 8) == 1) {
            int32_t local;
            local = (int32_t)elem;
            uint32_t r = CALL(Sfx_StartFade, &local, arg);
            if ((r & 0xffu) == 0) {
                return r & 0xffffff00u;
            }
        }

        idx++;
        off += 0x18;
        count = CALL(Sfx_GetCount);
    } while ((int32_t)idx < (int32_t)count);

    return (count & 0xffffff00u) | 1u;
}
