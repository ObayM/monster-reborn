#include "../decomp.h"

static int32_t sar32(int32_t v, unsigned n) {
    n &= 31u;
    if (n == 0) return v;
    uint32_t r = (uint32_t)v >> n;
    if (v < 0) r |= ~((uint32_t)0xffffffffu >> n);
    return (int32_t)r;
}

static int32_t magic_div15(int32_t x) {
    int64_t p = (int64_t)x * (int64_t)(int32_t)0x88888889;
    int32_t hi = (int32_t)((uint64_t)p >> 32);
    int32_t e = (int32_t)((uint32_t)hi + (uint32_t)x);
    int32_t q = sar32(e, 3);
    q = (int32_t)((uint32_t)q + ((uint32_t)q >> 31));
    return q;
}

GAME_FN(0x4885f0, THISCALL, uint32_t, IntroScreen_Update, (uint8_t *self, uint8_t *param)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t counter = *(int32_t *)(self + 0x14) + 4;
    *(int32_t *)(self + 0x14) = counter;

    uint32_t ebx;
    uint8_t flag;

    if (counter <= 0x78) {
        int32_t q4 = counter / 4;
        int32_t half = q4 / 2;
        uint32_t ecx = ((uint32_t)half << 8) - (uint32_t)half;
        ebx = (uint32_t)magic_div15((int32_t)ecx);

        uint32_t m = (uint32_t)q4 & 0x80000001u;
        if ((int32_t)m < 0) {
            m = (m - 1u) | 0xfffffffeu;
            m = m + 1u;
        }
        flag = (m == 1u) ? 1 : 0;
        *(uint8_t *)(frame + 0x10) = flag;
    } else if (counter < 0x168) {
        ebx = 0x100;
        flag = 1;
        *(uint8_t *)(frame + 0x10) = flag;
        if (*(uint32_t *)(self + 0x10) != 0) {
            uint8_t *base = *(uint8_t **)(self + 0xc);
            uint8_t *vt = *(uint8_t **)(base + 0x248);
            uint32_t r = CALL_THIS(*(uint32_t *)(vt + 0x2c), base + 0x248);
            if ((r & 0xffu) != 0) {
                *(uint32_t *)(self + 0x14) = 0x164;
            } else {
                uint8_t *base2 = *(uint8_t **)(self + 0xc);
                uint32_t r2 = CALL(Keys_IsPressed, base2 + 0x410, 6);
                if ((r2 & 0xffu) != 0) {
                    *(uint32_t *)(self + 0x14) = 0x164;
                }
            }
        }
    } else if (counter < 0x1e0) {
        int32_t t = 0x1e0 - counter;
        int32_t t4 = t / 4;
        int32_t half = t4 / 2;
        uint32_t ecx = ((uint32_t)half << 8) - (uint32_t)half;
        ebx = (uint32_t)magic_div15((int32_t)ecx);

        int32_t q4 = counter / 4;
        uint32_t m = (uint32_t)q4 & 0x80000001u;
        if ((int32_t)m < 0) {
            m = (m - 1u) | 0xfffffffeu;
            m = m + 1u;
        }
        flag = (m == 0u) ? 1 : 0;
        *(uint8_t *)(frame + 0x10) = flag;
    } else {
        int32_t index = *(int32_t *)(self + 0x10);
        uint8_t *vt18 = *(uint8_t **)(self + 0x18);
        uint32_t entry = *(uint32_t *)(uintptr_t)(ADDR(IntroScreen_StepIds) + (uint32_t)index * 4u);
        CALL_THIS(*(uint32_t *)(vt18 + 0xc), self + 0x18, entry);

        uint32_t newidx = *(uint32_t *)(self + 0x10) + 1u;
        *(uint32_t *)(self + 0x14) = 0;
        *(uint32_t *)(self + 0x10) = newidx;

        uint8_t *vtparam = *(uint8_t **)param;
        uint32_t result = CALL_THIS(*(uint32_t *)(vtparam + 0x44), param, 0);
        if (*(uint32_t *)(self + 0x10) == 3u) {
            uint8_t *obj4 = *(uint8_t **)(self + 4);
            uint8_t *vt4 = *(uint8_t **)obj4;
            result = CALL_THIS(*(uint32_t *)vt4, obj4, 2);
        }
        return result;
    }

    int32_t index = *(int32_t *)(self + 0x10);
    uint8_t *obj68 = *(uint8_t **)(self + 0x68);
    uint32_t entry = *(uint32_t *)(uintptr_t)(ADDR(IntroScreen_StepIds) + (uint32_t)index * 4u);
    *(uint32_t *)(frame + 0xc) = entry;

    uint8_t *vt68 = *(uint8_t **)obj68;
    CALL_THIS(*(uint32_t *)vt68, obj68, frame + 0xc);

    uint32_t local0 = *(uint32_t *)(frame + 0xc);
    uint8_t *vt18 = *(uint8_t **)(self + 0x18);
    CALL_THIS(*(uint32_t *)(vt18 + 8), self + 0x18, local0, 0xffffffffu);

    uint32_t array1_addr = (uint32_t)(uintptr_t)*(uint8_t **)(self + 0x40);
    uint32_t flag32 = *(uint32_t *)(frame + 0x10);
    local0 = *(uint32_t *)(frame + 0xc);
    *(uint32_t *)(uintptr_t)(array1_addr + local0 * 4u) = 0;

    uint32_t array2_addr = (uint32_t)(uintptr_t)*(uint8_t **)(self + 0x78);
    uint32_t local0b = *(uint32_t *)(frame + 0xc);
    uint32_t arg3 = *(uint32_t *)(uintptr_t)(array2_addr + local0b * 8u + 4u);
    uint8_t *arg2 = *(uint8_t **)(self + 0xc) + 0x38c;

    return CALL(Transition_DrawProgress, param, arg2, arg3, ebx, flag32);
}
