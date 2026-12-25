#include "../film.h"

/* arithmetic right shift by 6, with the sign bits put back by hand */
static int32_t sar6_i32(int32_t value) {
    uint32_t bits = (uint32_t)value >> 6;
    if (value < 0) bits |= 0xFC000000u;
    return (int32_t)bits;
}

/* arithmetic right shift by 8 */
static int32_t sar8_i32(int32_t value) {
    uint32_t bits = (uint32_t)value >> 8;
    if (value < 0) bits |= 0xFF000000u;
    return (int32_t)bits;
}

/* advances an object's action state and dispatches the target update/render call */
GAME_FN(0x475580, THISCALL, void, NewBadge_Draw, (uint8_t *self, uint8_t *target)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    uint32_t unk_cc = *(uint32_t *)(self + 0xcc);
    uint32_t frame_index = *(uint32_t *)(self + 0x30);
    *(uint32_t *)(frame + 0x18) = unk_cc;

    uint32_t frame_size = *(uint32_t *)(self + 0xd0);
    *(uint32_t *)(frame + 0x10) = 0;
    *(uint32_t *)(frame + 0x14) = frame_size * frame_index;
    *(uint32_t *)(frame + 0x1c) = (frame_index + 1u) * frame_size;

    /* outside the 0x40..0xc0 stretch the badge is opaque, inside it fades along a cosine */
    int32_t alpha = 0xff;
    int32_t pos = *(int32_t *)(self + 0x44);
    if (pos < 0x40) {
        uint32_t angle = ((uint32_t)pos) << 7;
        if (angle & 0x80000000u) angle += 0x3fu;
        int32_t shifted = sar6_i32((int32_t)angle);
        uint32_t entry = ((uint32_t)shifted - 0x80u) & 0x1ffu;
        alpha = sar8_i32(*(int32_t *)(ADDR(Math_Cosines) + entry * 4u));
    } else if (pos >= 0xc0) {
        uint32_t angle = ((uint32_t)(pos - 0xc0)) << 7;
        if (angle & 0x80000000u) angle += 0x3fu;
        int32_t shifted = sar6_i32((int32_t)angle);
        uint32_t entry = ((uint32_t)shifted) & 0x1ffu;
        alpha = sar8_i32(*(int32_t *)(ADDR(Math_Cosines) + entry * 4u));
    }

    uint32_t slot = *(uint32_t *)(self + 0x2c);
    uint32_t view = *(uint32_t *)(self + 0x20);
    *(uint32_t *)(frame + 0xc) = slot;

    uint32_t helper = *(uint32_t *)(view + 0x50);
    uint32_t helper_vtbl = *(uint32_t *)helper;
    CALL_THIS(*(uint32_t *)helper_vtbl, (void *)helper, (uint32_t)(frame + 0xc));

    uint32_t slot_read = *(uint32_t *)(frame + 0xc);
    uint32_t view_vtbl = *(uint32_t *)view;
    CALL_THIS(*(uint32_t *)(view_vtbl + 8), (void *)view, slot_read, 0xffffffffu);

    uint32_t clear_table = *(uint32_t *)(view + 0x28);
    slot_read = *(uint32_t *)(frame + 0xc);
    *(uint32_t *)(clear_table + slot_read * 4u) = 0;

    uint32_t surface_table = *(uint32_t *)(view + 0x60);
    slot_read = *(uint32_t *)(frame + 0xc);
    uint32_t surface = *(uint32_t *)(surface_table + slot_read * 8u + 4u);
    uint32_t surface_vtbl = *(uint32_t *)surface;
    uint32_t res = CALL_THIS(*(uint32_t *)(surface_vtbl + 0x40), (void *)surface);

    int32_t opaque = 0;
    uint8_t mode = 0;
    if ((uint8_t)res == 0 && *(uint32_t *)(self + 0x40) == 0) {
        opaque = 1;
        mode = *(uint8_t *)(self + 0xc8);
    }

    view = *(uint32_t *)(self + 0x20);
    slot = *(uint32_t *)(self + 0x2c);
    *(uint32_t *)(frame + 0xc) = slot;

    helper = *(uint32_t *)(view + 0x50);
    helper_vtbl = *(uint32_t *)helper;
    CALL_THIS(*(uint32_t *)helper_vtbl, (void *)helper, (uint32_t)(frame + 0xc));

    slot_read = *(uint32_t *)(frame + 0xc);
    view_vtbl = *(uint32_t *)view;
    CALL_THIS(*(uint32_t *)(view_vtbl + 8), (void *)view, slot_read, 0xffffffffu);

    clear_table = *(uint32_t *)(view + 0x28);
    slot_read = *(uint32_t *)(frame + 0xc);
    *(uint32_t *)(clear_table + slot_read * 4u) = 0;

    uint32_t unk_d8 = *(uint32_t *)(self + 0xd8);
    uint32_t unk_d4 = *(uint32_t *)(self + 0xd4);
    uint32_t target_vtbl = *(uint32_t *)target;
    surface_table = *(uint32_t *)(view + 0x60);
    uint32_t slot_now = *(uint32_t *)(frame + 0xc);
    uint32_t draw_surface = *(uint32_t *)(surface_table + slot_now * 8u + 4u);

    if (opaque) {
        if (mode != 0) {
            CALL_THIS(*(uint32_t *)(target_vtbl + 8), target,
                      draw_surface, unk_d4, unk_d8, (uint32_t)(frame + 0x10), 0, 0);
        } else {
            CALL_THIS(*(uint32_t *)(target_vtbl + 0xc), target,
                      draw_surface, unk_d4, unk_d8, (uint32_t)(frame + 0x10), 0, 0);
        }
    } else {
        CALL_THIS(*(uint32_t *)(target_vtbl + 0x48), target,
                  draw_surface, unk_d4, unk_d8, (uint32_t)alpha,
                  (uint32_t)(frame + 0x10), 0, 0);
    }

    uint32_t speed = *(uint32_t *)(self + 0x40);
    uint32_t new_pos = *(uint32_t *)(self + 0x44);
    uint32_t wrapped = (speed + new_pos) & 0x800000ffu;
    if ((int32_t)wrapped < 0) {
        wrapped = ((wrapped - 1u) | 0xffffff00u) + 1u;
    }
    *(uint32_t *)(self + 0x44) = wrapped;

    if (*(uint32_t *)(self + 0x28) == 2) {
        uint32_t node = *(uint32_t *)(self + 0x1c);
        uint32_t sentinel = (uint32_t)(self + 0x10);
        if (node != 0) {
            for (;;) {
                uint32_t next = *(uint32_t *)(node + 0xc);
                int32_t is_sentinel = (node == sentinel);
                *(uint32_t *)(node + 0x8) = 0;
                *(uint32_t *)(node + 0xc) = 0;
                if (is_sentinel) break;
                if (next == 0) break;
                node = next;
            }
        }
        uint32_t victim = *(uint32_t *)(self + 0x14);
        if (victim != 0) {
            uint32_t victim_vtbl = *(uint32_t *)victim;
            CALL_THIS(*(uint32_t *)victim_vtbl, (void *)victim, 1);
        }
    }
}
