#include "../pictures.h"

static uint32_t ReadU32(uint32_t address) { return *(uint32_t *)(uintptr_t)address; }
static void WriteU32(uint32_t address, uint32_t value) { *(uint32_t *)(uintptr_t)address = value; }

typedef struct HalfSize {
    int32_t half_width;
    int32_t half_height;
} HalfSize;
_Static_assert(sizeof(HalfSize) == 8, "HalfSize");

/* Draws the cards left to discard as a row of half-size card pictures. */
GAME_FN(0x441620, THISCALL, void, DiscardDialog_Draw, (uint32_t dialog, uint32_t surface)) {
    CALL(Dialog_Draw, dialog, surface);
    if (ReadU32(dialog + 0x14) != 0)
        return;

    int32_t card_width = (int32_t)GAME_VAR(uint32_t, ADDR(CardArt_MiniWidth));
    int32_t card_height = (int32_t)GAME_VAR(uint32_t, ADDR(CardArt_MiniHeight));
    int32_t half_width = card_width / 2;
    int32_t half_height = card_height / 2;
    int32_t step = half_height;
    int32_t count = (int32_t)CALL(Discard_GetLeft);

    {
        uint32_t double_width = (uint32_t)card_width + (uint32_t)card_width;
        int32_t available = (int32_t)(ReadU32(dialog + 0x2c) - double_width);
        int32_t needed = (int32_t)((uint32_t)count * (uint32_t)half_height);
        if (available < needed)
            step = available / count;
    }
    if (count <= 0)
        return;

    uint32_t offset = 0;
    int32_t remaining = count;
    while (remaining != 0) {
        HalfSize size;
        size.half_width = half_width;
        size.half_height = half_height;

        uint32_t x = offset;
        int32_t dialog_width = (int32_t)ReadU32(dialog + 0x2c);
        x -= (uint32_t)(dialog_width / 2);
        int32_t dialog_x = (int32_t)ReadU32(dialog + 0x1c);
        x += (uint32_t)dialog_x;
        x += (uint32_t)card_width;

        uint32_t slot = 0;

        uint32_t list = (uint32_t)CardArt_MiniList;
        uint32_t factory = ReadU32(list + 0x50);
        uint32_t factory_vtbl = ReadU32(factory);
        CALL_THIS(ReadU32(factory_vtbl), factory, (uint32_t)(uintptr_t)&slot);

        uint32_t list_vtbl = ReadU32(list);
        CALL_THIS(ReadU32(list_vtbl + 8), list, slot, 0xffffffffu);

        uint32_t slots = ReadU32(list + 0x28);
        WriteU32(slots + slot * 4u, 0);

        uint32_t surface_vtbl = ReadU32(surface);
        int32_t dialog_height = (int32_t)ReadU32(dialog + 0x30);
        int32_t dialog_y = (int32_t)ReadU32(dialog + 0x20);
        uint32_t picture = ReadU32(ReadU32(list + 0x60) + slot * 8u + 4u);
        uint32_t y = (uint32_t)dialog_y + ((uint32_t)(dialog_height / 2) - (uint32_t)(half_height / 2)) - 0x19u;
        x -= (uint32_t)(half_width / 2);
        uint32_t draw_x = x;

        CALL_THIS(ReadU32(surface_vtbl + 8), surface, picture, draw_x, y, 0, (uint32_t)(uintptr_t)&size, 0);

        offset += (uint32_t)step;
        remaining--;
    }
}
