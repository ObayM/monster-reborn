#include "../decomp.h"

static uint32_t VtableFn(uint32_t obj, uint32_t off) {
    return *(uint32_t *)(*(uint32_t *)obj + off);
}

/* scales and clips a rectangle, dispatching to one of four virtual methods */
GAME_FN(0x5582e0, CDECLCALL, uint32_t, Wipe_SmearRowsRun,
        (uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4,
         uint32_t arg5, uint32_t arg6, uint32_t arg7, uint32_t arg8, uint32_t arg9))
{
    int32_t count = (int32_t)arg5;
    uint32_t initial_mode = arg7;

    if (count <= 0) {
        return 0;
    }

    if (count >= 0x100 && initial_mode <= 3) {
        switch (initial_mode) {
        case 0:
            return CALL_THIS(VtableFn(arg2, 0xc), arg2, arg1, arg3, arg4, 0, 0, arg9);
        case 1:
            return CALL_THIS(VtableFn(arg2, 0x8), arg2, arg1, arg3, arg4, 0, 0, arg9);
        case 2:
            return CALL_THIS(VtableFn(arg2, 0x20), arg2, arg1, arg3, arg4, arg8, 0, 0, arg9);
        case 3:
            return CALL_THIS(VtableFn(arg2, 0x4c), arg2, arg1, arg3, arg4, 0, 0, arg9);
        }
    }

    uint32_t stk[9];
    stk[0] = arg1;
    stk[1] = arg2;
    stk[2] = arg3;
    stk[3] = arg4;
    stk[4] = arg5;
    stk[5] = arg6;
    stk[6] = arg7;
    stk[7] = arg8;
    stk[8] = arg9;

    uint32_t loc[8];
    loc[0] = ORIG_STACK(uint32_t, 0x10);
    loc[1] = ORIG_STACK(uint32_t, 0x14);

    uint32_t edi = stk[0];
    CALL_THIS(VtableFn(edi, 0x38), edi, (uint32_t)&stk[4], (uint32_t)&stk[0]);

    uint32_t esi = stk[1];
    CALL_THIS(VtableFn(esi, 0x38), esi, (uint32_t)&loc[1], (uint32_t)&loc[0]);

    uint32_t A = stk[4];
    uint32_t C = stk[0];

    loc[2] = A;
    loc[6] = A;
    loc[4] = 0;

    uint32_t product_bits = C * (uint32_t)count;
    int32_t product = (int32_t)product_bits;
    int32_t q = product / 256;

    if ((uint8_t)stk[5] != 0) {
        loc[7] = C;
        loc[5] = C - (uint32_t)q;
    } else {
        loc[7] = (uint32_t)q;
        loc[5] = 0;
    }

    uint32_t p9_late = stk[8];
    uint32_t p4_late = stk[3];

    if (initial_mode <= 3) {
        switch (stk[6]) {
        case 0:
            CALL_THIS(VtableFn(esi, 0xc), esi, edi, stk[2],
                      loc[5] + p4_late, (uint32_t)&loc[4], 0, p9_late);
            break;
        case 1:
            CALL_THIS(VtableFn(esi, 0x8), esi, edi, stk[2],
                      loc[5] + p4_late, (uint32_t)&loc[4], 0, p9_late);
            break;
        case 2:
            CALL_THIS(VtableFn(esi, 0x20), esi, edi, stk[2],
                      loc[5] + p4_late, stk[7], (uint32_t)&loc[4], 0, p9_late);
            break;
        case 3:
            CALL_THIS(VtableFn(esi, 0x4c), esi, edi, stk[2],
                      loc[5] + p4_late, (uint32_t)&loc[4], 0, p9_late);
            break;
        }
    }

    int32_t l24 = (int32_t)loc[5];
    if (l24 < 0) {
        return 0;
    }

    int32_t c_bound = (int32_t)stk[0];
    if ((int32_t)loc[7] > c_bound) {
        return 0;
    }

    uint32_t coord;
    if ((uint8_t)stk[5] != 0) {
        uint32_t ecx = (uint32_t)l24;
        coord = 0;
        loc[7] = ecx;
        uint32_t eax = ecx + p4_late;
        uint32_t new_ecx = ecx - 1;
        loc[5] = new_ecx;
        loc[3] = eax;
        if ((int32_t)new_ecx < 0) {
            loc[5] = 0;
        }
    } else {
        uint32_t eax = loc[7];
        uint32_t ecx = eax;
        coord = eax + p4_late;
        eax = eax + 1;
        loc[7] = eax;
        eax = loc[0] - ecx;
        loc[5] = ecx;
        eax = eax - p4_late;
        loc[3] = eax;
        if ((int32_t)ecx < 0) {
            loc[5] = 0;
        }
    }

    uint32_t c_after = stk[0];
    if ((int32_t)loc[7] > (int32_t)c_after) {
        loc[7] = c_after;
    }

    uint32_t mode2 = stk[6];
    if (mode2 > 3) {
        return 0;
    }

    switch (mode2) {
    case 0:
        CALL_THIS(VtableFn(esi, 0xc), esi, edi, stk[2], coord,
                  (uint32_t)&loc[4], (uint32_t)&loc[2], p9_late);
        break;
    case 1:
        CALL_THIS(VtableFn(esi, 0x8), esi, edi, stk[2], coord,
                  (uint32_t)&loc[4], (uint32_t)&loc[2], p9_late);
        break;
    case 2:
        CALL_THIS(VtableFn(esi, 0x20), esi, edi, stk[2], coord, stk[7],
                  (uint32_t)&loc[4], (uint32_t)&loc[2], p9_late);
        break;
    case 3:
        CALL_THIS(VtableFn(esi, 0x4c), esi, edi, stk[2], coord,
                  (uint32_t)&loc[4], (uint32_t)&loc[2], p9_late);
        break;
    }

    return 0;
}
