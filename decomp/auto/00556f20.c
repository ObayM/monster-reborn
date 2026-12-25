#include "../types/std.h"

static int32_t Sar16(uint32_t value) {
    if (value & 0x80000000u)
        return (int32_t)(value >> 16) - 0x10000;
    return (int32_t)(value >> 16);
}

/* Renders rows of strips, applying a table-scaled horizontal offset to each row. */
GAME_FN(0x556f20, CDECLCALL, uint32_t, Wipe_SwayRows1,
        (void *object, void *surface, uint32_t x, uint32_t y,
         int32_t amount, uint32_t mode, uint32_t extra, uint32_t flags))
{
    uint8_t *frame = (uint8_t *)guest_frame();

    if (amount <= 0)
        return 0;

    /* a full strength wipe with a known mode is a single plain draw */
    if (amount >= 0x100 && mode <= 3) {
        switch (mode) {
        case 0:
            return VCALL(object, 0x0c, surface, x, y, 0, 0, flags);
        case 1:
            return VCALL(object, 0x08, surface, x, y, 0, 0, flags);
        case 2:
            return VCALL(object, 0x20, surface, x, y, extra, 0, 0, flags);
        case 3:
            return VCALL(object, 0x4c, surface, x, y, 0, 0, flags);
        }
    }

    VCALL(surface, 0x38, frame + 8, frame + 4);

    uint8_t ready = Wipe_Cosines1Ready;
    if ((ready & 1) == 0) {
        Wipe_Cosines1Ready = ready | 1;
        CALL(Cosines_Init, ADDR(Wipe_Cosines1State));
        CALL(Exit_Register, AT_Cosines_Destruct2);
    }

    int32_t height = FIELD(int32_t, frame, 4);
    FIELD(uint32_t, frame, 0x30) = 0;
    if (height <= 0)
        return 0;

    uint32_t row_y = y;
    FIELD(uint32_t, frame, 0x2c) = 1u - y;
    uint32_t table_base = 0xffffff00u - y;

    for (;;) {
        uint32_t top = FIELD(uint32_t, frame, 0x30);
        uint32_t bottom = FIELD(uint32_t, frame, 0x2c) + row_y;
        int32_t right = FIELD(int32_t, frame, 8);

        WIN32(SetRect, frame + 0xc, 0, top, (uint32_t)right, bottom);

        if (mode <= 3) {
            uint32_t index = (table_base + row_y) & 0x1ff;
            uint32_t sway = (uint32_t)Math_Cosines[index] * (0xffu - (uint32_t)amount);
            uint32_t draw_x = x + (uint32_t)Sar16(sway << 1);

            switch (mode) {
            case 0:
                VCALL(object, 0x0c, surface, draw_x, row_y, frame + 0xc, 0, flags);
                break;
            case 1:
                VCALL(object, 0x08, surface, draw_x, row_y, frame + 0xc, 0, flags);
                break;
            case 2:
                VCALL(object, 0x20, surface, draw_x, row_y, extra, frame + 0xc, 0, flags);
                break;
            case 3:
                VCALL(object, 0x4c, surface, draw_x, row_y, frame + 0xc, 0, flags);
                break;
            }
        }

        uint32_t row = FIELD(uint32_t, frame, 0x30) + 1;
        FIELD(uint32_t, frame, 0x30) = row;
        row_y++;
        if ((int32_t)row >= height)
            break;
    }

    return 0;
}
