#include "../film.h"

/* Draws the label through the target surface: a frame of an animated picture strip taken from the shared
 * picture pool, or the label's own surface, centered within the label when asked. */
static uint32_t rd32(uint32_t addr) { return *(uint32_t *)(uintptr_t)addr; }
static uint8_t rd8(uint32_t addr) { return *(uint8_t *)(uintptr_t)addr; }
static void wr32(uint32_t addr, uint32_t value) { *(uint32_t *)(uintptr_t)addr = value; }
static uint32_t half_signed(uint32_t v) {
    uint32_t t = v + (v >> 31);
    return (t >> 1) | (t & 0x80000000u);
}

GAME_FN(0x46f9b0, THISCALL, uint32_t, Label_Draw, (uint8_t *self, uint8_t *target)) {
    uint8_t *fr = (uint8_t *)guest_frame();
    uint32_t self_a = (uint32_t)(uintptr_t)self;
    uint32_t target_a = (uint32_t)(uintptr_t)target;
    uint32_t fn;

    if (rd8(self_a + 0xc0) != 0) {
        uint32_t frame = (uint32_t)rd8(self_a + 0xc1) * rd32(self_a + 0xc8)
                       + rd32(self_a + 0xa8);
        if (frame == 0xffffffffu) {
            frame = 10;
        }

        uint32_t frame_width = rd32(self_a + 0x90);
        uint32_t next_frame = frame + 1;
        uint32_t pool = Label_Pictures;

        *(uint32_t *)(fr + 0x1c) = 0u;
        *(uint32_t *)(fr + 0x18) = frame_width * frame;
        *(uint32_t *)(fr + 0x20) = frame_width * next_frame;
        *(uint32_t *)(fr + 0x24) = rd32(self_a + 0x94);

        uint8_t keyed = rd8(self_a + 0xd6);

        *(uint32_t *)(fr + 0x10) = rd32(self_a + 0x98);

        uint32_t provider = rd32(pool + 0x50);
        uint32_t vtbl = rd32(provider);
        fn = rd32(vtbl);
        CALL_THIS(fn, (void *)(uintptr_t)provider, fr + 0x10);

        uint32_t picture = *(uint32_t *)(fr + 0x10);
        uint32_t pool_vtbl = rd32(pool);
        fn = rd32(pool_vtbl + 0x8);
        CALL_THIS(fn, (void *)(uintptr_t)pool, picture, 0xffffffffu);

        uint32_t slot_index = *(uint32_t *)(fr + 0x10);
        uint32_t slots = rd32(pool + 0x28);
        wr32(slots + slot_index * 4u, 0u);

        uint32_t target_vtbl = rd32(target_a);
        uint32_t x = rd32(self_a + 0xa0);
        uint32_t y = rd32(self_a + 0xa4);
        uint32_t picture_index = *(uint32_t *)(fr + 0x10);
        uint32_t entries = rd32(pool + 0x60);
        uint32_t picture_surface = rd32(entries + picture_index * 8u + 4u);

        fn = rd32(target_vtbl + (keyed != 0 ? 0xcu : 0x8u));
        return CALL_THIS(fn, (void *)(uintptr_t)target_a,
                         picture_surface, x, y, fr + 0x18, 0u, 0u);
    }

    if (rd8(self_a + 0xd4) != 0) {
        uint32_t surface_vtbl = rd32(self_a + 0x10);
        fn = rd32(surface_vtbl + 0x38);
        CALL_THIS(fn, (void *)(uintptr_t)(self_a + 0x10), fr + 0x14, fr + 0x10);

        uint8_t keyed = rd8(self_a + 0xd6);
        uint32_t target_vtbl = rd32(target_a);
        uint32_t measured_width = *(uint32_t *)(fr + 0x14);
        uint32_t measured_height = *(uint32_t *)(fr + 0x10);

        uint32_t x = rd32(self_a + 0xb8)
                   + rd32(self_a + 0xa0)
                   + half_signed(measured_width);
        uint32_t y = rd32(self_a + 0xbc)
                   + rd32(self_a + 0xa4)
                   + half_signed(measured_height);

        fn = rd32(target_vtbl + (keyed != 0 ? 0xcu : 0x8u));
        return CALL_THIS(fn, (void *)(uintptr_t)target_a,
                         (void *)(uintptr_t)(self_a + 0x10), x, y, 0u,
                         (void *)(uintptr_t)(self_a + 0xb0), 0u);
    }

    uint32_t target_vtbl = rd32(target_a);
    fn = rd32(target_vtbl + (rd8(self_a + 0xd6) != 0 ? 0xcu : 0x8u));
    return CALL_THIS(fn, (void *)(uintptr_t)target_a,
                     (void *)(uintptr_t)(self_a + 0x10),
                     rd32(self_a + 0xa0),
                     rd32(self_a + 0xa4),
                     0u, 0u, 0u);
}
