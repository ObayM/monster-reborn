#include "../decomp.h"

/* tears down a static tree and releases its associated refcounted object once */
GAME_FN(0x495560, CDECLCALL, void, Cleanup_495560, (void)) {
    uint8_t flag;
    uint32_t local;
    uint32_t node;
    uint32_t first;
    uint32_t ref;

    flag = GAME_VAR(uint8_t, 0x5f34f0);
    if ((flag & 2) != 0)
        return;
    GAME_VAR(uint8_t, 0x5f34f0) = (uint8_t)(flag | 2);

    local = 0x5f34e0;
    node = GAME_VAR(uint32_t, 0x5f34e4);
    first = *(uint32_t *)(uintptr_t)node;

    CALL(Tree_EraseRange_495e40, 0x5f34e0, &local, first, node);

    CALL(sub_54a2d0, GAME_VAR(uint32_t, 0x5f34e4));

    GAME_VAR(uint32_t, 0x5f34e4) = 0;
    GAME_VAR(uint32_t, 0x5f34ec) = 0;

    CALL(CritSec_Enter, (uint32_t)(uintptr_t)&local);

    ref = GAME_VAR(uint32_t, 0x5f3518) - 1;
    GAME_VAR(uint32_t, 0x5f3518) = ref;
    if (ref == 0) {
        CALL(sub_54a2d0, GAME_VAR(uint32_t, 0x5f3514));
        GAME_VAR(uint32_t, 0x5f3514) = 0;
    }

    CALL_THIS(AT_sub_5c1ec9, (uint32_t)(uintptr_t)&local);
}
