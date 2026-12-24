#include "../decomp.h"

static uint32_t mem_r32(uint32_t addr) {
    return *(volatile uint32_t *)(uintptr_t)addr;
}

static void mem_w32(uint32_t addr, uint32_t val) {
    *(volatile uint32_t *)(uintptr_t)addr = val;
}

static uint16_t mem_r16(uint32_t addr) {
    return *(volatile uint16_t *)(uintptr_t)addr;
}

static uint8_t mem_r8(uint32_t addr) {
    return *(volatile uint8_t *)(uintptr_t)addr;
}

static uint32_t frame_r32(uint8_t *frame, uint32_t off) {
    return *(volatile uint32_t *)(frame + off);
}

static void frame_w32(uint8_t *frame, uint32_t off, uint32_t val) {
    *(volatile uint32_t *)(frame + off) = val;
}

static int32_t sar32_bits(int32_t x, unsigned n) {
    uint32_t u = (uint32_t)x;
    if (n == 0) return x;
    uint32_t r = u >> n;
    if (x < 0) r |= ~0u << (32u - n);
    return (int32_t)r;
}

GAME_FN(0x44fa10, THISCALL, uint32_t, sub_44fa10, (uint32_t self, uint32_t arg1)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    uint32_t a = mem_r32(self + 0x10u);
    uint32_t flags = (uint32_t)mem_r16(self + 0x1c);
    uint32_t global_byte = (uint32_t)GAME_VAR(uint8_t, 0xa54e5c);

    uint32_t ecx = ((~global_byte) & 1u) ^ ((~flags) & 1u);
    uint32_t angle = (((flags >> 14) & 1u) + ecx * 2u) << 7;
    uint32_t ebx = (a + 0x40u) << 8;

    frame_w32(frame, 0x18, angle);

    if ((int32_t)ebx <= 0x8000) {
        uint32_t table_idx = (a + 0x38u) & 0x1ffu;
        int32_t ebp = sar32_bits((int32_t)mem_r32(0xa52ee8u + table_idx * 4u), 8);

        frame_w32(frame, 0x10, mem_r32(self + 0x20u));

        uint32_t global_obj = GAME_VAR(uint32_t, 0x5f2ff8);
        uint32_t obj78 = mem_r32(global_obj + 0x50u);
        uint32_t vt78 = mem_r32(obj78);
        CALL_THIS(mem_r32(vt78), obj78,
                  (uint32_t)(uintptr_t)(frame + 0x10));

        uint32_t idx = frame_r32(frame, 0x10);
        uint32_t vt_global = mem_r32(global_obj);
        CALL_THIS(mem_r32(vt_global + 8u), global_obj, idx, 0xffffffffu);

        uint32_t zero_arr = mem_r32(global_obj + 0x28u);
        mem_w32(zero_arr + idx * 4u, 0u);

        uint32_t obj_arr = mem_r32(global_obj + 0x60u);
        uint32_t obj_ptr = mem_r32(obj_arr + idx * 8u + 4u);
        uint32_t x = mem_r32(self + 0x14u);
        uint32_t y = mem_r32(self + 0x18u);
        uint32_t angle2 = frame_r32(frame, 0x18);

        return CALL_CDECL(0x422c00u, arg1, obj_ptr, x, y, angle2,
                          ebx, ebx, (uint32_t)ebp);
    }

    uint32_t table_idx = (a - 0xa0u) & 0x1ffu;
    int32_t t = (int32_t)(mem_r32(0xa52ee8u + table_idx * 4u) * 3u);
    t = sar32_bits(t, 10);
    frame_w32(frame, 0x18, (uint32_t)t);
    if (t > 0xff) {
        frame_w32(frame, 0x18, 0xffu);
    }

    uint32_t esi = self + 0x28u;
    uint32_t obj78 = mem_r32(self + 0x78u);

    frame_w32(frame, 0x10, 0u);
    uint32_t vt78 = mem_r32(obj78);
    CALL_THIS(mem_r32(vt78), obj78,
              (uint32_t)(uintptr_t)(frame + 0x10));

    uint32_t idx = frame_r32(frame, 0x10);
    uint32_t vt_esi = mem_r32(esi);
    CALL_THIS(mem_r32(vt_esi + 8u), esi, idx, 0xffffffffu);

    uint32_t zero_arr = mem_r32(esi + 0x28u);
    mem_w32(zero_arr + idx * 4u, 0u);

    uint32_t obj_arr = mem_r32(esi + 0x60u);
    uint32_t obj_ptr = mem_r32(obj_arr + idx * 8u + 4u);
    uint32_t vt_obj = mem_r32(obj_ptr);
    CALL_THIS(mem_r32(vt_obj + 0x38u), obj_ptr,
              (uint32_t)(uintptr_t)(frame + 0x20),
              (uint32_t)(uintptr_t)(frame + 0x14));

    int32_t divisor = (int32_t)frame_r32(frame, 0x14);
    uint32_t a_now = mem_r32(self + 0x10u);
    int32_t prod = (int32_t)(a_now * 5u);
    int32_t q = prod / 8;
    int32_t rem = q % divisor;
    frame_w32(frame, 0x10, (uint32_t)rem);

    int32_t g4 = GAME_VAR(int32_t, 0x5f3004);
    int32_t g8 = GAME_VAR(int32_t, 0x5f3008);
    int32_t ebx_s = g4;
    int32_t ebp_s = g8;
    if ((mem_r8(self + 0x1du) & 0x40u) != 0) {
        ebx_s = g8;
        ebp_s = g4;
    }

    int32_t sum = (int32_t)((uint32_t)rem + (uint32_t)ebp_s);
    frame_w32(frame, 0x28, (uint32_t)rem);
    int32_t second = sum % divisor;
    frame_w32(frame, 0x24, 0u);
    frame_w32(frame, 0x2c, (uint32_t)ebx_s);
    frame_w32(frame, 0x30, (uint32_t)second);

    if (second < rem) {
        frame_w32(frame, 0x34, 0u);
        frame_w32(frame, 0x38, 0u);
        frame_w32(frame, 0x10, 0u);
        frame_w32(frame, 0x3c, (uint32_t)ebx_s);
        frame_w32(frame, 0x40, (uint32_t)second);

        uint32_t obj78_w = mem_r32(esi + 0x50u);
        uint32_t vt78_w = mem_r32(obj78_w);
        CALL_THIS(mem_r32(vt78_w), obj78_w,
                  (uint32_t)(uintptr_t)(frame + 0x10));

        uint32_t idx_w = frame_r32(frame, 0x10);
        uint32_t vt_esi_w = mem_r32(esi);
        CALL_THIS(mem_r32(vt_esi_w + 8u), esi, idx_w, 0xffffffffu);

        uint32_t zero_arr_w = mem_r32(esi + 0x28u);
        mem_w32(zero_arr_w + idx_w * 4u, 0u);

        uint32_t target = frame_r32(frame, 0x48);
        uint32_t target_vt = mem_r32(target);

        uint32_t obj_arr_w = mem_r32(esi + 0x60u);
        uint32_t obj_ptr_w = mem_r32(obj_arr_w + idx_w * 8u + 4u);

        int32_t y = (int32_t)mem_r32(self + 0x18u);
        int32_t yprime = (int32_t)((uint32_t)y
                                 - (uint32_t)(ebp_s / 2)
                                 - (uint32_t)rem
                                 + frame_r32(frame, 0x14));

        frame_w32(frame, 0x1c, target_vt);

        int32_t x = (int32_t)mem_r32(self + 0x14u);
        int32_t xprime = (int32_t)((uint32_t)x - (uint32_t)(ebx_s / 2));

        uint32_t vt_call = frame_r32(frame, 0x1c);
        CALL_THIS(mem_r32(vt_call + 0x18u), target,
                  obj_ptr_w, (uint32_t)xprime, (uint32_t)yprime,
                  frame_r32(frame, 0x18),
                  (uint32_t)(uintptr_t)(frame + 0x34), 0u, 0u);

        frame_w32(frame, 0x30, frame_r32(frame, 0x14));
    }

    uint32_t obj78_c = mem_r32(esi + 0x50u);
    frame_w32(frame, 0x10, 0u);
    uint32_t vt78_c = mem_r32(obj78_c);
    CALL_THIS(mem_r32(vt78_c), obj78_c,
              (uint32_t)(uintptr_t)(frame + 0x10));

    uint32_t idx_c = frame_r32(frame, 0x10);
    uint32_t vt_esi_c = mem_r32(esi);
    CALL_THIS(mem_r32(vt_esi_c + 8u), esi, idx_c, 0xffffffffu);

    uint32_t zero_arr_c = mem_r32(esi + 0x28u);
    mem_w32(zero_arr_c + idx_c * 4u, 0u);

    uint32_t target2 = frame_r32(frame, 0x48);
    uint32_t target2_vt = mem_r32(target2);
    frame_w32(frame, 0x48, target2_vt);

    int32_t y = (int32_t)mem_r32(self + 0x18u);
    int32_t ybase = (int32_t)((uint32_t)y - (uint32_t)(ebp_s / 2));

    int32_t x = (int32_t)mem_r32(self + 0x14u);
    int32_t xbase = (int32_t)((uint32_t)x - (uint32_t)(ebx_s / 2));

    uint32_t obj_arr_c = mem_r32(esi + 0x60u);
    uint32_t obj_ptr_c = mem_r32(obj_arr_c + idx_c * 8u + 4u);

    uint32_t vt_slot = frame_r32(frame, 0x48);
    return CALL_THIS(mem_r32(vt_slot + 0x18u), target2,
                     obj_ptr_c, (uint32_t)xbase, (uint32_t)ybase,
                     frame_r32(frame, 0x18),
                     (uint32_t)(uintptr_t)(frame + 0x24), 0u, 0u);
}
