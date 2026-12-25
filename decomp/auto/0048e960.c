#include "../decomp.h"

/* one-shot cleanup of a global tree and the reference-counted object that owns it */
GAME_FN(0x48e960, THISCALL, void, PluginSet_Destruct, (uint32_t self)) {
    uint8_t flags = PluginSet_Destroyed;
    if ((flags & 1) != 0)
        return;
    PluginSet_Destroyed = (uint8_t)(flags | 1);

    uint32_t slot = ADDR(PluginSet_Global);
    uint32_t *head = (uint32_t *)PluginSet_Head;
    uint32_t first = *head;

    CALL(PluginSet_EraseRange, (void *)ADDR(PluginSet_Global), &slot, (void *)first, head);

    head = (uint32_t *)PluginSet_Head;
    CALL(Mem_Free, head);

    PluginSet_Head = 0;
    PluginSet_Count = 0;
    CALL(CritSec_Enter, &slot);

    uint32_t count = PluginSet_NilUsers - 1;
    PluginSet_NilUsers = count;
    if (count == 0) {
        uint32_t *nil = (uint32_t *)PluginSet_Nil;
        CALL(Mem_Free, nil);
        PluginSet_Nil = 0;
    }

    CALL_THIS(AT_CritSec_Leave, &slot);
}
