#include "../types/trunk_panel.h"

/* fills one row from the deck table entry at base + idx: card id, its flag, copy count and the limit label */
GAME_FN(0x46d980, THISCALL, void, TrunkPanel_FillRow, (TrunkPanel *self, int32_t idx)) {
    uint32_t base = CALL_THIS(FIELD(uint32_t, self->scroll.control.vtbl, 0x2c), &self->scroll);
    uint32_t entry_offset = (base + idx) * 0x10;

    uint8_t *table = (uint8_t *)self->table;
    uint8_t *entry = FIELD(uint8_t *, FIELD(uint8_t *, table, 0xe4) + entry_offset, 4);
    uint8_t *row = FIELD(uint8_t *, FIELD(uint8_t *, table, 0x54) + idx * 0x10, 4);
    uint32_t card = FIELD(uint32_t, entry, 0);
    FIELD(uint32_t, row, 0x50) = card;
    FIELD(uint32_t, row, 0x14) = card;

    table = (uint8_t *)self->table;
    row = FIELD(uint8_t *, FIELD(uint8_t *, table, 0x54) + idx * 0x10, 4);
    FIELD(uint8_t, row, 4) = 1;

    table = (uint8_t *)self->table;
    entry = FIELD(uint8_t *, FIELD(uint8_t *, table, 0xe4) + entry_offset, 4);
    row = FIELD(uint8_t *, FIELD(uint8_t *, table, 0x54) + idx * 0x10, 4);
    FIELD(uint32_t, row, 0x4c) = FIELD(uint32_t, entry, 4);

    table = (uint8_t *)self->table;
    entry = FIELD(uint8_t *, FIELD(uint8_t *, table, 0xe4) + entry_offset, 4);
    CALL(TrunkPanel_SetCount, self, idx, FIELD(uint32_t, entry, 4));

    table = (uint8_t *)self->table;
    entry = FIELD(uint8_t *, FIELD(uint8_t *, table, 0xe4) + entry_offset, 4);
    int32_t limit = (int32_t)CALL(Card_GetLimit, FIELD(uint32_t, entry, 0));
    if (limit == 3) {
        self->limits[idx].base.active = 0;
        return;
    }
    self->limits[idx].base.active = 1;
    CALL(Label_SetCell, &self->limits[idx], limit);
}
