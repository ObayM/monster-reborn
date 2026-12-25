#include "../decomp.h"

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
    uint8_t *frame;
    uint32_t vtbl;
    int32_t height;
    uint32_t current;
    uint32_t table_base;
    uint8_t ready;

    frame = (uint8_t *)guest_frame();

    if (amount <= 0)
        return 0;

    if (amount >= 0x100 && mode <= 3u) {
        vtbl = FIELD(uint32_t, object, 0);
        switch (mode) {
        case 0:
            return CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x0c), object,
                             surface, x, y, 0u, 0u, flags);
        case 1:
            return CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x08), object,
                             surface, x, y, 0u, 0u, flags);
        case 2:
            return CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x20), object,
                             surface, x, y, extra, 0u, 0u, flags);
        case 3:
            return CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x4c), object,
                             surface, x, y, 0u, 0u, flags);
        }
    }

    vtbl = FIELD(uint32_t, surface, 0);
    CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x38), surface,
              frame + 8, frame + 4);

    ready = GAME_VAR(uint8_t, 0xa52ecd);
    if ((ready & 1u) == 0) {
        GAME_VAR(uint8_t, 0xa52ecd) = (uint8_t)(ready | 1u);
        CALL(Cosines_Init, (void *)(uintptr_t)0xa52ecc);
        CALL(Exit_Register, AT_Cosines_Destruct2);
    }

    height = FIELD(int32_t, frame, 4);
    FIELD(uint32_t, frame, 0x30) = 0u;
    if (height <= 0)
        return 0;

    current = y;
    FIELD(uint32_t, frame, 0x2c) = 1u - y;
    table_base = 0xffffff00u - y;

    for (;;) {
        uint32_t top = FIELD(uint32_t, frame, 0x30);
        uint32_t bottom = FIELD(uint32_t, frame, 0x2c) + current;
        int32_t right = FIELD(int32_t, frame, 8);

        WIN32(SetRect, frame + 0xc, 0u,
                 top, (uint32_t)right, bottom);

        if (mode <= 3u) {
            uint32_t index = (table_base + current) & 0x1ffu;
            uint32_t table_value = (uint32_t)((int32_t *)(uintptr_t)0xa52ee8)[index];
            uint32_t product = table_value * (0xffu - (uint32_t)amount);
            int32_t shifted = Sar16(product << 1);
            uint32_t row_x = x + (uint32_t)shifted;
            uint32_t object_vtbl = FIELD(uint32_t, object, 0);

            switch (mode) {
            case 0:
                CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)object_vtbl, 0x0c), object,
                          surface, row_x, current, frame + 0xc, 0u, flags);
                break;
            case 1:
                CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)object_vtbl, 0x08), object,
                          surface, row_x, current, frame + 0xc, 0u, flags);
                break;
            case 2:
                CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)object_vtbl, 0x20), object,
                          surface, row_x, current, extra, frame + 0xc, 0u, flags);
                break;
            case 3:
                CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)object_vtbl, 0x4c), object,
                          surface, row_x, current, frame + 0xc, 0u, flags);
                break;
            }
        }

        {
            uint32_t next = FIELD(uint32_t, frame, 0x30) + 1u;
            FIELD(uint32_t, frame, 0x30) = next;
            current += 1u;
            if ((int32_t)next >= height)
                break;
        }
    }

    return 0;
}
