#include "../decomp.h"

/* clears an index slot and flags an entry, then re-acquires slots for each global entry */
GAME_FN(0x444c10, THISCALL, void, Match_UpdateBanner, (uint8_t *self)) {
    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0x10);
    uint32_t count;
    uint32_t idx;
    int i;

    if (*(uint32_t *)(self + 0x10) != 0) return;
    if (*(uint32_t *)(self + 0x14) != 0) return;

    {
        uint8_t *obj = *(uint8_t **)(self + 0x6c);
        uint32_t *vt = *(uint32_t **)obj;
        *slot = 0;
        CALL_THIS(vt[0], obj, slot);
    }
    idx = *slot;
    {
        uint8_t *obj = self + 0x1c;
        uint32_t *vt = *(uint32_t **)obj;
        CALL_THIS(vt[2], obj, idx, 0xffffffffu);
    }
    {
        uint32_t *arr = *(uint32_t **)(self + 0x44);
        arr[idx] = 0;
    }
    {
        uint8_t *base = *(uint8_t **)(self + 0x7c);
        uint8_t *entry = *(uint8_t **)(base + idx * 8 + 4);
        entry[0x7a] = 1;
    }

    count = Match_DuelCount;
    if (count == 0) return;

    for (i = 0; i < (int)count; i++) {
        uint8_t *entry;

        {
            uint8_t *obj = *(uint8_t **)(self + 0x6c);
            uint32_t *vt = *(uint32_t **)obj;
            *slot = 0;
            CALL_THIS(vt[0], obj, slot);
        }
        idx = *slot;
        {
            uint8_t *obj = self + 0x1c;
            uint32_t *vt = *(uint32_t **)obj;
            CALL_THIS(vt[2], obj, idx, 0xffffffffu);
        }
        {
            uint32_t *arr = *(uint32_t **)(self + 0x44);
            arr[idx] = 0;
        }
        {
            uint8_t *base = *(uint8_t **)(self + 0x7c);
            entry = *(uint8_t **)(base + idx * 8 + 4);
        }
        CALL(Match_DrawResultMarks, self, (uint32_t)(uintptr_t)entry, (uint32_t)i, 0, 0, 0);
    }
}
