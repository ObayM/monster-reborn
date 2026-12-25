#include "../decomp.h"

/* Unloads slots in a range whose priority is at most the limit. */
GAME_FN(0x549c30, THISCALL, void, AssetList_UnloadByPriority, (uint32_t *self, int32_t start, int32_t end, int32_t limit)) {
    int32_t i;
    for (i = start; i < end; i++) {
        if (((int32_t *)self[7])[i] <= limit) {
            CALL_THIS(((uint32_t *)self[0])[3], self, i);
        }
    }
}
