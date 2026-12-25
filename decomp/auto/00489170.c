#include "../decomp.h"

#define VTBL(o, off) FIELD(uint32_t, FIELD(uint32_t, o, 0), off)

/* asks the list's picker which row *slot is, selects it and clears its mark */
static void SelectSlot(uint8_t *list, int32_t *slot)
{
    uint32_t picker = FIELD(uint32_t, list, 0x50);

    CALL_THIS(VTBL(picker, 0), picker, slot);
    CALL_THIS(VTBL(list, 8), list, *slot, 0xffffffffu);
    FIELD(uint32_t, FIELD(uint32_t, list, 0x28), *slot * 4) = 0;
}

static uint32_t RowSprite(uint8_t *list, int32_t slot)
{
    return FIELD(uint32_t, FIELD(uint32_t, list, 0x60), slot * 8 + 4);
}

/* updates the transition sprites/slots for an object, driven by the phase value */
GAME_FN(0x489170, THISCALL, void, TitleScreen_DrawMenuSlide, (uint8_t *self, uint8_t *obj, int32_t phase)) {
    uint8_t *list = self + 0x24;
    uint32_t objvt = FIELD(uint32_t, obj, 0);

    uint32_t idx = CALL(ImageList_Get, list, 5u);
    CALL_THIS(FIELD(uint32_t, objvt, 0xc), obj, idx, 0u, 0u, 0u, 0u, 0u);

    if (phase >= 0x80) {
        int32_t duration = FIELD(int32_t, FIELD(uint32_t, self, 0x2c), 0x34);
        int32_t alpha = phase * 4 - 0x200;
        if (alpha > 0x100) {
            alpha = 0x100;
        }

        int32_t slot = 6;
        SelectSlot(list, &slot);
        CALL_THIS(VTBL(obj, 0x48), obj, RowSprite(list, slot), duration / 1000,
                  duration % 1000, alpha, 0u, 0u, 0u);

        if (FIELD(int32_t, self, 0x10) == 1 && FIELD(int32_t, self, 0x18) == 0xc0) {
            FIELD(int32_t, self, 0x18) = 0x100;
        }
        return;
    }

    int32_t row = 0x16;
    int32_t in_weight = phase * 2;
    int32_t out_weight = (0x80 - phase) * 2;

    for (int32_t off = 0xa8; off < 0xd8; off += 0x18, row += 3, in_weight += 0x10, out_weight -= 0x10) {
        int32_t slot = row - 1;
        SelectSlot(list, &slot);
        uint32_t sprite = RowSprite(list, slot);
        int32_t x, y, w, h;
        FIELD(uint8_t, sprite, 0x7a) = 1;
        CALL_THIS(VTBL(sprite, 0x38), sprite, &x, &y);

        uint32_t times = FIELD(uint32_t, self, 0x2c);
        x = 0x136;
        int32_t duration = FIELD(int32_t, times, off + 0xc);
        slot = row;
        SelectSlot(list, &slot);
        uint32_t mask = RowSprite(list, slot);
        CALL_THIS(VTBL(mask, 0x38), mask, &w, &h);

        int32_t seconds = duration / 1000;
        int32_t blend = ((seconds - x) * in_weight + (seconds + 0x230) * out_weight) / 256;
        CALL(Surface_FillRect, sprite, 0u);

        slot = row;
        SelectSlot(list, &slot);
        CALL(Surface_BlitConvert, sprite, RowSprite(list, slot), seconds - blend, 0u, 0u, 0u, 0u);

        slot = row + 1;
        SelectSlot(list, &slot);
        CALL_THIS(VTBL(sprite, 0x94), sprite, RowSprite(list, slot),
                  0u, 0xffu, 0u, 0xffu, 0u);

        CALL_THIS(VTBL(obj, 0x9c), obj, sprite, blend, duration % 1000, 0u, 0u, 0u);
    }
}
