#include "../types/std.h"

/* Clears a manager-assigned slot index and dispatches an event object supplied by the caller */
GAME_FN(0x41c8b0, THISCALL, uint32_t, DuelDetail_DrawFrameRow, (uint8_t *self, uint32_t *dispatcher, uint32_t event)) {
    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0x8);
    *slot = 1;

    uint32_t *manager = *(uint32_t **)(self + 0x230);
    VCALL(manager, 0, slot);

    uint32_t index = *slot;
    VCALL(self + 0x1e0, 8, index, 0xffffffffu);

    index = *slot;
    uint32_t *slot_table = *(uint32_t **)(self + 0x208);
    slot_table[index] = 0;

    uint32_t *entry_table = *(uint32_t **)(self + 0x240);
    uint32_t entry = entry_table[index * 2 + 1];
    uint32_t count = *(uint32_t *)(self + 0x1bc);
    return VCALL(dispatcher, 0xc, entry, count - 1, event, 0, 0, 0);
}
