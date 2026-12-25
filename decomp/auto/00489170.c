#include "../decomp.h"

#define VT_489170(o, off) FIELD(uint32_t, FIELD(uint32_t, o, 0), off)

/* asks the list's picker which row *slot is, selects it and clears its mark */
static void SelectSlot_489170(uint8_t *list, int32_t *slot)
{
    uint32_t picker = FIELD(uint32_t, list, 0x50);

    CALL_THIS(VT_489170(picker, 0), picker, slot);
    CALL_THIS(VT_489170(list, 8), list, *slot, 0xffffffffu);
    FIELD(uint32_t, FIELD(uint32_t, list, 0x28), *slot * 4) = 0;
}

static uint32_t Sprite_489170(uint8_t *list, int32_t slot)
{
    return FIELD(uint32_t, FIELD(uint32_t, list, 0x60), slot * 8 + 4);
}

/* updates the transition sprites/slots for an object, driven by the phase value */
GAME_FN(0x489170, THISCALL, void, TitleScreen_DrawMenuSlide, (uint8_t *self, uint8_t *obj, int32_t val)) {
    uint8_t *list = self + 0x24;
    uint32_t objvt = FIELD(uint32_t, obj, 0);

    uint32_t idx = CALL(ImageList_Get, list, 5u);
    CALL_THIS(FIELD(uint32_t, objvt, 0xc), obj, idx, 0u, 0u, 0u, 0u, 0u);

    if (val >= 0x80) {
        int32_t time = FIELD(int32_t, FIELD(uint32_t, self, 0x2c), 0x34);
        int32_t alpha = val * 4 - 0x200;
        if (alpha > 0x100) {
            alpha = 0x100;
        }

        int32_t slot = 6;
        SelectSlot_489170(list, &slot);
        CALL_THIS(VT_489170(obj, 0x48), obj, Sprite_489170(list, slot), time / 1000,
                  time % 1000, alpha, 0u, 0u, 0u);

        if (FIELD(int32_t, self, 0x10) == 1 && FIELD(int32_t, self, 0x18) == 0xc0) {
            FIELD(int32_t, self, 0x18) = 0x100;
        }
        return;
    }

    int32_t row = 0x16;
    int32_t weight = val * 2;
    int32_t rest = (0x80 - val) * 2;

    for (int32_t off = 0xa8; off < 0xd8; off += 0x18, row += 3, weight += 0x10, rest -= 0x10) {
        int32_t slot = row - 1;
        SelectSlot_489170(list, &slot);
        uint32_t sprite = Sprite_489170(list, slot);
        int32_t x, y, w, h;
        FIELD(uint8_t, sprite, 0x7a) = 1;
        CALL_THIS(VT_489170(sprite, 0x38), sprite, &x, &y);

        uint32_t times = FIELD(uint32_t, self, 0x2c);
        x = 0x136;
        int32_t time = FIELD(int32_t, times, off + 0xc);
        slot = row;
        SelectSlot_489170(list, &slot);
        uint32_t other = Sprite_489170(list, slot);
        CALL_THIS(VT_489170(other, 0x38), other, &w, &h);

        int32_t q = time / 1000;
        int32_t blend = ((q - x) * weight + (q + 0x230) * rest) / 256;
        CALL(Surface_FillRect, sprite, 0u);

        slot = row;
        SelectSlot_489170(list, &slot);
        CALL(Surface_BlitConvert, sprite, Sprite_489170(list, slot), q - blend, 0u, 0u, 0u, 0u);

        slot = row + 1;
        SelectSlot_489170(list, &slot);
        CALL_THIS(VT_489170(sprite, 0x94), sprite, Sprite_489170(list, slot),
                  0u, 0xffu, 0u, 0xffu, 0u);

        CALL_THIS(VT_489170(obj, 0x9c), obj, sprite, blend, time % 1000, 0u, 0u, 0u);
    }
}
