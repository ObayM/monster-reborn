#include "../decomp.h"

static int32_t sar6_i32(int32_t v) {
    uint32_t r = (uint32_t)v >> 6;
    if (v < 0) r |= 0xFC000000u;
    return (int32_t)r;
}

static int32_t sar8_i32(int32_t v) {
    uint32_t r = (uint32_t)v >> 8;
    if (v < 0) r |= 0xFF000000u;
    return (int32_t)r;
}

/* advances an object's action state and dispatches the target update/render call */
GAME_FN(0x475580, THISCALL, void, NewBadge_Draw, (uint8_t *self, uint8_t *target)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    uint32_t vcc = *(uint32_t *)(self + 0xcc);
    uint32_t v30 = *(uint32_t *)(self + 0x30);
    *(uint32_t *)(frame + 0x18) = vcc;

    uint32_t vd0 = *(uint32_t *)(self + 0xd0);
    *(uint32_t *)(frame + 0x10) = 0;
    *(uint32_t *)(frame + 0x14) = vd0 * v30;
    *(uint32_t *)(frame + 0x1c) = (v30 + 1u) * vd0;

    int32_t ebp_val = 0xff;
    int32_t x = *(int32_t *)(self + 0x44);
    if (x < 0x40) {
        uint32_t y = ((uint32_t)x) << 7;
        if (y & 0x80000000u) y += 0x3fu;
        int32_t z = sar6_i32((int32_t)y);
        uint32_t idx = ((uint32_t)z - 0x80u) & 0x1ffu;
        ebp_val = sar8_i32(*(int32_t *)(ADDR(Math_Cosines) + idx * 4u));
    } else if (x >= 0xc0) {
        uint32_t y = ((uint32_t)(x - 0xc0)) << 7;
        if (y & 0x80000000u) y += 0x3fu;
        int32_t z = sar6_i32((int32_t)y);
        uint32_t idx = ((uint32_t)z) & 0x1ffu;
        ebp_val = sar8_i32(*(int32_t *)(ADDR(Math_Cosines) + idx * 4u));
    }

    uint32_t v2c = *(uint32_t *)(self + 0x2c);
    uint32_t edi_obj = *(uint32_t *)(self + 0x20);
    *(uint32_t *)(frame + 0xc) = v2c;

    uint32_t obj50 = *(uint32_t *)(edi_obj + 0x50);
    uint32_t vtbl50 = *(uint32_t *)obj50;
    CALL_THIS(*(uint32_t *)vtbl50, (void *)obj50, (uint32_t)(frame + 0xc));

    uint32_t idx1 = *(uint32_t *)(frame + 0xc);
    uint32_t vtbl_edi = *(uint32_t *)edi_obj;
    CALL_THIS(*(uint32_t *)(vtbl_edi + 8), (void *)edi_obj, idx1, 0xffffffffu);

    uint32_t arr = *(uint32_t *)(edi_obj + 0x28);
    idx1 = *(uint32_t *)(frame + 0xc);
    *(uint32_t *)(arr + idx1 * 4u) = 0;

    uint32_t arr60 = *(uint32_t *)(edi_obj + 0x60);
    idx1 = *(uint32_t *)(frame + 0xc);
    uint32_t obj60 = *(uint32_t *)(arr60 + idx1 * 8u + 4u);
    uint32_t vtbl60 = *(uint32_t *)obj60;
    uint32_t res = CALL_THIS(*(uint32_t *)(vtbl60 + 0x40), (void *)obj60);

    int branchA = 0;
    uint8_t flag = 0;
    if ((uint8_t)res == 0 && *(uint32_t *)(self + 0x40) == 0) {
        branchA = 1;
        flag = *(uint8_t *)(self + 0xc8);
    }

    edi_obj = *(uint32_t *)(self + 0x20);
    v2c = *(uint32_t *)(self + 0x2c);
    *(uint32_t *)(frame + 0xc) = v2c;

    obj50 = *(uint32_t *)(edi_obj + 0x50);
    vtbl50 = *(uint32_t *)obj50;
    CALL_THIS(*(uint32_t *)vtbl50, (void *)obj50, (uint32_t)(frame + 0xc));

    idx1 = *(uint32_t *)(frame + 0xc);
    vtbl_edi = *(uint32_t *)edi_obj;
    CALL_THIS(*(uint32_t *)(vtbl_edi + 8), (void *)edi_obj, idx1, 0xffffffffu);

    arr = *(uint32_t *)(edi_obj + 0x28);
    idx1 = *(uint32_t *)(frame + 0xc);
    *(uint32_t *)(arr + idx1 * 4u) = 0;

    uint32_t d8 = *(uint32_t *)(self + 0xd8);
    uint32_t d4 = *(uint32_t *)(self + 0xd4);
    uint32_t target_vtbl = *(uint32_t *)target;
    arr60 = *(uint32_t *)(edi_obj + 0x60);
    uint32_t idx2 = *(uint32_t *)(frame + 0xc);
    uint32_t obj_t = *(uint32_t *)(arr60 + idx2 * 8u + 4u);

    if (branchA) {
        if (flag != 0) {
            CALL_THIS(*(uint32_t *)(target_vtbl + 8), target,
                      obj_t, d4, d8, (uint32_t)(frame + 0x10), 0, 0);
        } else {
            CALL_THIS(*(uint32_t *)(target_vtbl + 0xc), target,
                      obj_t, d4, d8, (uint32_t)(frame + 0x10), 0, 0);
        }
    } else {
        CALL_THIS(*(uint32_t *)(target_vtbl + 0x48), target,
                  obj_t, d4, d8, (uint32_t)ebp_val,
                  (uint32_t)(frame + 0x10), 0, 0);
    }

    uint32_t v40 = *(uint32_t *)(self + 0x40);
    uint32_t v44 = *(uint32_t *)(self + 0x44);
    uint32_t v = (v40 + v44) & 0x800000ffu;
    if ((int32_t)v < 0) {
        v = ((v - 1u) | 0xffffff00u) + 1u;
    }
    *(uint32_t *)(self + 0x44) = v;

    if (*(uint32_t *)(self + 0x28) == 2) {
        uint32_t node = *(uint32_t *)(self + 0x1c);
        uint32_t sentinel = (uint32_t)(self + 0x10);
        if (node != 0) {
            for (;;) {
                uint32_t next = *(uint32_t *)(node + 0xc);
                int is_sentinel = (node == sentinel);
                *(uint32_t *)(node + 0x8) = 0;
                *(uint32_t *)(node + 0xc) = 0;
                if (is_sentinel) break;
                if (next == 0) break;
                node = next;
            }
        }
        uint32_t victim = *(uint32_t *)(self + 0x14);
        if (victim != 0) {
            uint32_t vtbl = *(uint32_t *)victim;
            CALL_THIS(*(uint32_t *)vtbl, (void *)victim, 1);
        }
    }
}
