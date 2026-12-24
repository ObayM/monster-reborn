#include "../decomp.h"

static uint32_t GetVtableEntry(uint32_t obj, uint32_t off) {
    uint32_t vtbl = *(uint32_t *)(uintptr_t)obj;
    return *(uint32_t *)(uintptr_t)(vtbl + off);
}

static uint32_t Sar16(uint32_t x) {
    return (x & 0x80000000u) ? ~((~x) >> 16) : (x >> 16);
}

/* draws scanlines of a source region using the selected alpha/blend mode */
GAME_FN(0x5574a0, CDECLCALL, uint32_t, Surface_BlitRows_5574a0,
        (uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, int32_t arg5,
         uint32_t arg6, uint32_t arg7, uint32_t arg8))
{
    uint8_t *frame = (uint8_t *)guest_frame();

    if (arg5 <= 0) return 0;

    if (arg5 >= 256 && arg6 <= 3) {
        uint32_t fn;
        switch (arg6) {
        case 0:
            fn = GetVtableEntry(arg1, 0x0c);
            return CALL_THIS(fn, (void *)(uintptr_t)arg1, arg2, arg3, arg4, 0u, 0u, arg8);
        case 1:
            fn = GetVtableEntry(arg1, 0x08);
            return CALL_THIS(fn, (void *)(uintptr_t)arg1, arg2, arg3, arg4, 0u, 0u, arg8);
        case 2:
            fn = GetVtableEntry(arg1, 0x20);
            return CALL_THIS(fn, (void *)(uintptr_t)arg1, arg2, arg3, arg4, arg7, 0u, 0u, arg8);
        case 3:
            fn = GetVtableEntry(arg1, 0x4c);
            return CALL_THIS(fn, (void *)(uintptr_t)arg1, arg2, arg3, arg4, 0u, 0u, arg8);
        }
    }

    {
        uint32_t fn2 = GetVtableEntry(arg2, 0x38);
        CALL_THIS(fn2, (void *)(uintptr_t)arg2, frame + 0x08, frame + 0x04);
    }

    {
        uint8_t flags = GAME_VAR(uint8_t, 0x00a52ec9);
        if ((flags & 1u) == 0) {
            flags |= 1u;
            GAME_VAR(uint8_t, 0x00a52ec9) = flags;
            CALL_THIS(0x0055dcf0, (void *)(uintptr_t)0x00a52ec8);
            CALL_CDECL(0x005c387c, 0x00557750u);
        }
    }

    *(uint32_t *)(frame + 0x30) = 0;
    if ((int32_t)*(uint32_t *)(frame + 0x04) <= 0) return 0;

    {
        uint32_t y = arg4;
        uint32_t ebx = 0xffffff00u;
        *(uint32_t *)(frame + 0x2c) = 1u - arg4;

        for (;;) {
            uint32_t top = *(uint32_t *)(frame + 0x30);
            uint32_t right = *(uint32_t *)(frame + 0x08);
            uint32_t bottom = *(uint32_t *)(frame + 0x2c) + y;

            CALL_STD(GAME_VAR(uint32_t, 0x005da2ac), frame + 0x0c, 0u, top, right, bottom);

            if (arg6 <= 3u) {
                uint32_t entry = (&GAME_VAR(uint32_t, 0x00a52ee8))[ebx & 0x1ffu];
                uint32_t x = arg3 + Sar16(entry * (255u - (uint32_t)arg5));

                switch (arg6) {
                case 0: {
                    uint32_t fn = GetVtableEntry(arg1, 0x0c);
                    CALL_THIS(fn, (void *)(uintptr_t)arg1, arg2, x, y, frame + 0x0c, 0u, arg8);
                    break;
                }
                case 1: {
                    uint32_t fn = GetVtableEntry(arg1, 0x08);
                    CALL_THIS(fn, (void *)(uintptr_t)arg1, arg2, x, y, frame + 0x0c, 0u, arg8);
                    break;
                }
                case 2: {
                    uint32_t fn = GetVtableEntry(arg1, 0x20);
                    CALL_THIS(fn, (void *)(uintptr_t)arg1, arg2, x, y, arg7, frame + 0x0c, 0u, arg8);
                    break;
                }
                case 3: {
                    uint32_t fn = GetVtableEntry(arg1, 0x4c);
                    CALL_THIS(fn, (void *)(uintptr_t)arg1, arg2, x, y, frame + 0x0c, 0u, arg8);
                    break;
                }
                }
            }

            uint32_t newtop = *(uint32_t *)(frame + 0x30) + 1u;
            int32_t height = (int32_t)*(uint32_t *)(frame + 0x04);
            y += 1u;
            ebx += 8u;
            *(uint32_t *)(frame + 0x30) = newtop;
            if ((int32_t)newtop >= height) break;
        }
    }

    return 0;
}
