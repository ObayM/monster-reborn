#include "../decomp.h"

static int32_t sar16_556f20(uint32_t v) {
    if (v & 0x80000000u)
        return (int32_t)(v >> 16) - 0x10000;
    return (int32_t)(v >> 16);
}

/* Renders rows of strips, applying a table-scaled horizontal offset to each row. */
GAME_FN(0x556f20, CDECLCALL, uint32_t, sub_556f20,
        (void *arg1, void *arg2, uint32_t arg3, uint32_t arg4,
         int32_t arg5, uint32_t arg6, uint32_t arg7, uint32_t arg8))
{
    uint8_t *frame;
    uint32_t vtbl;
    int32_t height;
    uint32_t current;
    uint32_t table_base;
    uint8_t flags;

    frame = (uint8_t *)guest_frame();

    if (arg5 <= 0)
        return 0;

    if (arg5 >= 0x100 && arg6 <= 3u) {
        vtbl = FIELD(uint32_t, arg1, 0);
        switch (arg6) {
        case 0:
            return CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x0c), arg1,
                             arg2, arg3, arg4, 0u, 0u, arg8);
        case 1:
            return CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x08), arg1,
                             arg2, arg3, arg4, 0u, 0u, arg8);
        case 2:
            return CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x20), arg1,
                             arg2, arg3, arg4, arg7, 0u, 0u, arg8);
        case 3:
            return CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x4c), arg1,
                             arg2, arg3, arg4, 0u, 0u, arg8);
        }
    }

    vtbl = FIELD(uint32_t, arg2, 0);
    CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x38), arg2,
              frame + 8, frame + 4);

    flags = GAME_VAR(uint8_t, 0xa52ecd);
    if ((flags & 1u) == 0) {
        GAME_VAR(uint8_t, 0xa52ecd) = (uint8_t)(flags | 1u);
        CALL(Cosines_Init, (void *)(uintptr_t)0xa52ecc);
        CALL(sub_5c387c, AT_Nothing_5571e0);
    }

    height = FIELD(int32_t, frame, 4);
    FIELD(uint32_t, frame, 0x30) = 0u;
    if (height <= 0)
        return 0;

    current = arg4;
    FIELD(uint32_t, frame, 0x2c) = 1u - arg4;
    table_base = 0xffffff00u - arg4;

    for (;;) {
        uint32_t top = FIELD(uint32_t, frame, 0x30);
        uint32_t bottom = FIELD(uint32_t, frame, 0x2c) + current;
        int32_t right = FIELD(int32_t, frame, 8);

        CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), frame + 0xc, 0u,
                 top, (uint32_t)right, bottom);

        if (arg6 <= 3u) {
            uint32_t idx = (table_base + current) & 0x1ffu;
            uint32_t tbl = (uint32_t)((int32_t *)(uintptr_t)0xa52ee8)[idx];
            uint32_t prod = tbl * (0xffu - (uint32_t)arg5);
            int32_t delta = sar16_556f20(prod << 1);
            uint32_t x = arg3 + (uint32_t)delta;
            uint32_t objvtbl = FIELD(uint32_t, arg1, 0);

            switch (arg6) {
            case 0:
                CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)objvtbl, 0x0c), arg1,
                          arg2, x, current, frame + 0xc, 0u, arg8);
                break;
            case 1:
                CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)objvtbl, 0x08), arg1,
                          arg2, x, current, frame + 0xc, 0u, arg8);
                break;
            case 2:
                CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)objvtbl, 0x20), arg1,
                          arg2, x, current, arg7, frame + 0xc, 0u, arg8);
                break;
            case 3:
                CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)objvtbl, 0x4c), arg1,
                          arg2, x, current, frame + 0xc, 0u, arg8);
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
