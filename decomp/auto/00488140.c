#include "../types/popup.h"

/* computes timing fields +0x2c/+0x30 from queried values and the second argument */
GAME_FN(0x488140, THISCALL, uint32_t, Dialog_FitSize, (Dialog *self, uint32_t unused, uint32_t extra)) {
    uint8_t *fr = (uint8_t *)guest_frame();
    uint8_t *inner = (uint8_t *)self + 0x5c;
    uint32_t *list, *entry;
    uint32_t index, width, spacing, margin, total;

    *(uint32_t *)(fr + 0x8) = 0;

    /* which of the dialog's entries to measure */
    index = 0;
    VCALL(FIELD(uint32_t *, self, 0xac), 0, fr + 0x8);
    index = *(uint32_t *)(fr + 0x8);

    VCALL(inner, 8, index, 0xffffffff);
    FIELD(uint32_t *, inner, 0x28)[index] = 0;

    list = FIELD(uint32_t *, inner, 0x60);
    entry = (uint32_t *)list[index * 2 + 1];
    VCALL(entry, 0x38, fr + 0xc, fr + 0x10);

    width = *(uint32_t *)(fr + 0xc);
    spacing = FIELD(uint32_t *, self, 0x64)[1];
    FIELD(uint32_t, self, 0x2c) = width - (uint32_t)((int32_t)(spacing << 1) / 1000);

    margin = FIELD(uint32_t, self, 0x44) != 0 ? 0x28 : 0;
    total = margin + extra;
    FIELD(uint32_t, self, 0x30) = (total & 1) + total;
    return total;
}
