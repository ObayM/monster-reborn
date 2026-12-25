#include "../decomp.h"

/* builds a temporary shared-ref on the frame and updates a grid cell based on adjusted coordinates */
GAME_FN(0x47d580, THISCALL, uint32_t, AlbumScrollBar_HandleMouse, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t vt, retp, obj, objvt;
    uint32_t nextp, prevp, obj2, obj2vt;
    uint32_t f18, f14, v0c, f1c, sum1, aval, v08, f20, sum2, limit, bval;
    uint32_t upper, branch, slot_off, init;
    uint32_t alloc, alloc_vt, idx, grid_vt;
    uint32_t arr, table, cell, cell_vt;
    uint32_t shifted, a_arg, res;

    vt = FIELD(uint32_t, self, 0x00);
    retp = CALL_THIS(FIELD(uint32_t, (void *)vt, 0x24), self, frame + 0x18);
    obj = FIELD(uint32_t, (void *)retp, 0x04);
    objvt = FIELD(uint32_t, (void *)obj, 0x00);
    CALL_THIS(FIELD(uint32_t, (void *)objvt, 0x04), (void *)obj, frame + 0x0c, frame + 0x08);

    FIELD(uint32_t, frame, 0x18) = ADDR(SharedRef_MouseVtable);

    nextp = FIELD(uint32_t, frame, 0x20);
    if (nextp != 0) {
        if ((uint8_t *)nextp == frame + 0x18) {
            obj2 = FIELD(uint32_t, frame, 0x1c);
            if (obj2 != 0) {
                obj2vt = FIELD(uint32_t, (void *)obj2, 0x00);
                CALL_THIS(FIELD(uint32_t, (void *)obj2vt, 0x24), (void *)obj2, 1);
            }
        } else {
            prevp = FIELD(uint32_t, frame, 0x24);
            FIELD(uint32_t, (void *)nextp, 0x0c) = prevp;
            prevp = FIELD(uint32_t, frame, 0x24);
            nextp = FIELD(uint32_t, frame, 0x20);
            FIELD(uint32_t, (void *)prevp, 0x08) = nextp;
        }
    }

    f18 = FIELD(uint32_t, self, 0x18);
    f14 = FIELD(uint32_t, self, 0x14);
    v0c = FIELD(uint32_t, frame, 0x0c);
    f1c = FIELD(uint32_t, self, 0x1c);
    sum1 = f18 + f14;
    aval = v0c - sum1;
    v08 = FIELD(uint32_t, frame, 0x08);
    FIELD(uint32_t, frame, 0x0c) = aval;
    f20 = FIELD(uint32_t, self, 0x20);
    sum2 = f20 + f1c;
    limit = FIELD(uint32_t, self, 0x44);
    bval = v08 - sum2;
    FIELD(uint32_t, self, 0x24) = 0;
    FIELD(uint32_t, frame, 0x08) = bval;

    if ((int32_t)bval < (int32_t)limit) {
        branch = 0;
        slot_off = 0x10;
        init = 4;
    } else {
        upper = limit + FIELD(uint32_t, self, 0x4c);
        if ((int32_t)bval >= (int32_t)upper) {
            branch = 2;
            slot_off = 0x14;
            init = 7;
        } else {
            branch = 1;
            slot_off = 0x10;
            init = 0;
        }
    }

    alloc = FIELD(uint32_t, self, 0xb4);
    FIELD(uint32_t, frame, slot_off) = init;
    alloc_vt = FIELD(uint32_t, (void *)alloc, 0x00);
    CALL_THIS(FIELD(uint32_t, (void *)alloc_vt, 0x00), (void *)alloc, frame + slot_off);

    idx = FIELD(uint32_t, frame, slot_off);
    grid_vt = FIELD(uint32_t, self, 0x64);
    CALL_THIS(FIELD(uint32_t, (void *)grid_vt, 0x08), (void *)(self + 0x64), idx, 0xffffffffu);

    idx = FIELD(uint32_t, frame, slot_off);
    arr = FIELD(uint32_t, self, 0x8c);
    *(uint32_t *)((uint8_t *)arr + idx * 4) = 0;

    idx = FIELD(uint32_t, frame, slot_off);
    table = FIELD(uint32_t, self, 0xc4);
    cell = *(uint32_t *)((uint8_t *)table + idx * 8 + 4);

    if (branch == 0) {
        shifted = FIELD(uint32_t, frame, 0x08);
    } else if (branch == 1) {
        shifted = FIELD(uint32_t, frame, 0x08) - FIELD(uint32_t, self, 0x44);
    } else {
        shifted = FIELD(uint32_t, frame, 0x08) - FIELD(uint32_t, self, 0x44);
        shifted = shifted - FIELD(uint32_t, self, 0x4c);
    }

    a_arg = FIELD(uint32_t, frame, 0x0c);
    cell_vt = FIELD(uint32_t, (void *)cell, 0x00);
    res = CALL_THIS(FIELD(uint32_t, (void *)cell_vt, 0x6c), (void *)cell, a_arg, shifted);

    if (res != 0) {
        return CALL(ScrollBar_SetHitRegion, self);
    }
    return 0;
}
