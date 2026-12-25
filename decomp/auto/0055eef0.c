#include "../decomp.h"

/* iterates the global list, calling a virtual method on each entry and advancing the iterator */
GAME_FN(0x55eef0, CDECLCALL, uint32_t, Sound_ReloadAllLost, (void)) {
    uint32_t sentinel = Sound_SetHead;
    uint32_t it = FIELD(uint32_t, (void *)sentinel, 0x0);

    while (it != sentinel) {
        uint32_t obj = FIELD(uint32_t, (void *)it, 0xc);
        uint32_t vtbl = FIELD(uint32_t, (void *)obj, 0x0);
        uint32_t method = FIELD(uint32_t, (void *)vtbl, 0x4c);

        CALL_THIS(method, (void *)obj);
        CALL(SoundSetIterator_Increment, &it);

        sentinel = Sound_SetHead;
    }

    return 0;
}
