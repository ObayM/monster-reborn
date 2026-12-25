#include "../decomp.h"

/* MSVC exception handler: locates the active handler record and dispatches the filter or handler. */
GAME_FN(0x5cc618, CDECLCALL, int32_t, Except_Handle, (uint32_t key, uint32_t pointers)) {
    uint32_t *ptd = (uint32_t *)CALL(Crt_GetPtd);
    uint32_t *entry = (uint32_t *)CALL(Except_FindEntry, key, FIELD(uint32_t, ptd, 0x50));

    if (entry == NULL) {
        return (int32_t)WIN32(UnhandledExceptionFilter, pointers);
    }

    uint32_t handler = entry[2];
    if (handler == 0) {
        return (int32_t)WIN32(UnhandledExceptionFilter, pointers);
    }

    if (handler == 5) {
        entry[2] = 0;
        return 1;
    }

    if (handler == 1) {
        return -1;
    }

    uint32_t saved_pointers = FIELD(uint32_t, ptd, 0x54);
    FIELD(uint32_t, ptd, 0x54) = pointers;

    uint32_t scope = entry[1];
    if (scope == 8) {
        uint32_t start = Except_FirstMathEntry;
        uint32_t end = Except_MathEntryCount + start;

        if ((int32_t)start < (int32_t)end) {
            uint32_t off = (start + start * 2) << 2;
            do {
                uint32_t base = FIELD(uint32_t, ptd, 0x50);
                off += 0x0c;
                *(uint32_t *)(base + off - 4) = 0;

                uint32_t first = Except_FirstMathEntry;
                uint32_t count = Except_MathEntryCount;
                start = start + 1;
                end = first + count;
            } while ((int32_t)start < (int32_t)end);
        }

        uint32_t code = entry[0];
        uint32_t old_control = FIELD(uint32_t, ptd, 0x58);

        if (code == 0xc000008e) {
            FIELD(uint32_t, ptd, 0x58) = 0x83;
        } else if (code == 0xc0000090) {
            FIELD(uint32_t, ptd, 0x58) = 0x81;
        } else if (code == 0xc0000091) {
            FIELD(uint32_t, ptd, 0x58) = 0x84;
        } else if (code == 0xc0000093) {
            FIELD(uint32_t, ptd, 0x58) = 0x85;
        } else if (code == 0xc000008d) {
            FIELD(uint32_t, ptd, 0x58) = 0x82;
        } else if (code == 0xc000008f) {
            FIELD(uint32_t, ptd, 0x58) = 0x86;
        } else if (code == 0xc0000092) {
            FIELD(uint32_t, ptd, 0x58) = 0x8a;
        }

        CALL_CDECL(handler, 8, FIELD(uint32_t, ptd, 0x58));
        FIELD(uint32_t, ptd, 0x58) = old_control;
    } else {
        entry[2] = 0;
        CALL_CDECL(handler, scope);
    }

    FIELD(uint32_t, ptd, 0x54) = saved_pointers;
    return -1;
}
