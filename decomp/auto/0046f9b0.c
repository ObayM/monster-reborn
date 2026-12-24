#include "../decomp.h"

/* Dispatches a screen element draw through one of the active render interfaces. */
static uint32_t rd32_46f9b0(uint32_t addr) { return *(uint32_t *)(uintptr_t)addr; }
static uint8_t rd8_46f9b0(uint32_t addr) { return *(uint8_t *)(uintptr_t)addr; }
static void wr32_46f9b0(uint32_t addr, uint32_t value) { *(uint32_t *)(uintptr_t)addr = value; }
static uint32_t half_signed_46f9b0(uint32_t v) {
    uint32_t t = v + (v >> 31);
    return (t >> 1) | (t & 0x80000000u);
}

GAME_FN(0x46f9b0, THISCALL, uint32_t, sub_46f9b0, (uint8_t *self, uint8_t *param2)) {
    uint8_t *fr = (uint8_t *)guest_frame();
    uint32_t self_a = (uint32_t)(uintptr_t)self;
    uint32_t param2_a = (uint32_t)(uintptr_t)param2;
    uint32_t fn;

    if (rd8_46f9b0(self_a + 0xc0) != 0) {
        uint32_t idx = (uint32_t)rd8_46f9b0(self_a + 0xc1) * rd32_46f9b0(self_a + 0xc8)
                     + rd32_46f9b0(self_a + 0xa8);
        if (idx == 0xffffffffu) {
            idx = 10u;
        }

        uint32_t stride = rd32_46f9b0(self_a + 0x90);
        uint32_t next = idx + 1u;
        uint32_t g = GAME_VAR(uint32_t, 0x5f3380);

        *(uint32_t *)(fr + 0x1c) = 0u;
        *(uint32_t *)(fr + 0x18) = stride * idx;
        *(uint32_t *)(fr + 0x20) = stride * next;
        *(uint32_t *)(fr + 0x24) = rd32_46f9b0(self_a + 0x94);

        uint8_t d6 = rd8_46f9b0(self_a + 0xd6);

        *(uint32_t *)(fr + 0x10) = rd32_46f9b0(self_a + 0x98);

        uint32_t obj50 = rd32_46f9b0(g + 0x50);
        uint32_t vt = rd32_46f9b0(obj50);
        fn = rd32_46f9b0(vt);
        CALL_THIS(fn, (void *)(uintptr_t)obj50, fr + 0x10);

        uint32_t value10 = *(uint32_t *)(fr + 0x10);
        uint32_t g_vt = rd32_46f9b0(g);
        fn = rd32_46f9b0(g_vt + 0x8);
        CALL_THIS(fn, (void *)(uintptr_t)g, value10, 0xffffffffu);

        uint32_t store_idx = *(uint32_t *)(fr + 0x10);
        uint32_t array_ptr = rd32_46f9b0(g + 0x28);
        wr32_46f9b0(array_ptr + store_idx * 4u, 0u);

        uint32_t vt_p2 = rd32_46f9b0(param2_a);
        uint32_t arg2 = rd32_46f9b0(self_a + 0xa0);
        uint32_t arg3 = rd32_46f9b0(self_a + 0xa4);
        uint32_t idx2 = *(uint32_t *)(fr + 0x10);
        uint32_t entry_list = rd32_46f9b0(g + 0x60);
        uint32_t arg1 = rd32_46f9b0(entry_list + idx2 * 8u + 4u);

        fn = rd32_46f9b0(vt_p2 + (d6 != 0 ? 0xcu : 0x8u));
        return CALL_THIS(fn, (void *)(uintptr_t)param2_a,
                         arg1, arg2, arg3, fr + 0x18, 0u, 0u);
    }

    if (rd8_46f9b0(self_a + 0xd4) != 0) {
        uint32_t vt10 = rd32_46f9b0(self_a + 0x10);
        fn = rd32_46f9b0(vt10 + 0x38);
        CALL_THIS(fn, (void *)(uintptr_t)(self_a + 0x10), fr + 0x14, fr + 0x10);

        uint8_t d6 = rd8_46f9b0(self_a + 0xd6);
        uint32_t vt_p2 = rd32_46f9b0(param2_a);
        uint32_t slot14 = *(uint32_t *)(fr + 0x14);
        uint32_t slot10 = *(uint32_t *)(fr + 0x10);

        uint32_t x = rd32_46f9b0(self_a + 0xb8)
                   + rd32_46f9b0(self_a + 0xa0)
                   + half_signed_46f9b0(slot14);
        uint32_t y = rd32_46f9b0(self_a + 0xbc)
                   + rd32_46f9b0(self_a + 0xa4)
                   + half_signed_46f9b0(slot10);

        fn = rd32_46f9b0(vt_p2 + (d6 != 0 ? 0xcu : 0x8u));
        return CALL_THIS(fn, (void *)(uintptr_t)param2_a,
                         (void *)(uintptr_t)(self_a + 0x10), x, y, 0u,
                         (void *)(uintptr_t)(self_a + 0xb0), 0u);
    }

    uint32_t vt_p2 = rd32_46f9b0(param2_a);
    fn = rd32_46f9b0(vt_p2 + (rd8_46f9b0(self_a + 0xd6) != 0 ? 0xcu : 0x8u));
    return CALL_THIS(fn, (void *)(uintptr_t)param2_a,
                     (void *)(uintptr_t)(self_a + 0x10),
                     rd32_46f9b0(self_a + 0xa0),
                     rd32_46f9b0(self_a + 0xa4),
                     0u, 0u, 0u);
}
