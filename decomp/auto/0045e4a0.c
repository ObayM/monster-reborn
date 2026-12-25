#include "../decomp.h"

static int32_t sar_32_exact(int32_t v, uint32_t n) {
    uint32_t sh = n & 31u;
    uint32_t u = (uint32_t)v;
    if (v < 0) {
        return (int32_t)~((~u) >> sh);
    }
    return (int32_t)(u >> sh);
}

static int32_t div2_trunc(int32_t v) {
    uint32_t u = (uint32_t)v;
    uint32_t adjusted = u + (u >> 31);
    return sar_32_exact((int32_t)adjusted, 1);
}

/* Updates two positioned entries in the object's indexed tables. */
GAME_FN(0x45e4a0, THISCALL, uint32_t, sub_45e4a0, (uint8_t *self, uint8_t *arg)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t v0 = *(int32_t *)(self + 0x10);
    int32_t ebx;
    int32_t ebp;
    uint16_t u;
    uint64_t r;
    int32_t high;
    int32_t gv;
    int32_t coord_y;
    int32_t limit;
    int32_t s08;
    int32_t s14;
    uint32_t prod;
    uint32_t mask;
    int32_t scaled;
    int32_t half1c;
    int32_t half08;
    int32_t arg3;
    int32_t half18;
    uint32_t idx;
    uint32_t base;
    uint32_t obj;
    uint32_t *vt;
    uint32_t result;

    if (v0 < 0) {
        return (uint32_t)v0;
    }

    u = *(uint16_t *)(self + 0x18);
    r = CALL64(Place_GetScreenPos,
                     (uint32_t)(u & 1u),
                     (uint32_t)((u >> 1) & 0x1fu),
                     (uint32_t)((u >> 6) & 0xffu));

    ebx = (int32_t)(uint32_t)r;
    high = (int32_t)(uint32_t)(r >> 32);

    if ((*(uint8_t *)(self + 0x18) & 0x3eu) == 0x16u) {
        gv = GAME_VAR(int32_t, 0x5f3000);
        gv = div2_trunc(gv);
    } else {
        gv = GAME_VAR(int32_t, 0x5f3008);
    }

    *(int32_t *)(frame + 0x14) = high;
    gv = div2_trunc(gv);
    coord_y = (int32_t)((uint32_t)high - (uint32_t)gv);
    *(int32_t *)(frame + 0x14) = coord_y;

    ebp = 0x100;
    if (*(int32_t *)(self + 0x14) < 0x10) {
        uint32_t ti = ((uint32_t)*(int32_t *)(self + 0x14) * 8u - 0x80u) & 0x1ffu;
        int32_t tv = *(int32_t *)(uintptr_t)(0xa52ee8u + ti * 4u);
        ebp = sar_32_exact(tv, 8);
    }

    *(uint32_t *)(frame + 0x04) = *(uint32_t *)(self + 0x10);
    obj = *(uint32_t *)(self + 0x6c);
    vt = *(uint32_t **)(uintptr_t)obj;
    CALL_THIS(vt[0], (void *)(uintptr_t)obj, (void *)(frame + 0x04));

    idx = *(uint32_t *)(frame + 0x04);
    vt = *(uint32_t **)(self + 0x1c);
    CALL_THIS(vt[2], (void *)(self + 0x1c), idx, 0xffffffffu);

    base = *(uint32_t *)(self + 0x44);
    idx = *(uint32_t *)(frame + 0x04);
    *(uint32_t *)(uintptr_t)(base + idx * 4u) = 0;

    base = *(uint32_t *)(self + 0x7c);
    idx = *(uint32_t *)(frame + 0x04);
    obj = *(uint32_t *)(uintptr_t)(base + idx * 8u + 4u);
    vt = *(uint32_t **)(uintptr_t)obj;
    CALL_THIS(vt[14], (void *)(uintptr_t)obj,
              (void *)(frame + 0x0c), (void *)(frame + 0x08));

    limit = (int32_t)(800u - (uint32_t)div2_trunc(*(int32_t *)(frame + 0x0c)));
    if (ebx >= limit) {
        ebx = limit;
    }

    s08 = *(int32_t *)(frame + 0x08);
    s14 = *(int32_t *)(frame + 0x14);
    if (s14 <= s08) {
        s14 = s08;
        *(int32_t *)(frame + 0x14) = s14;
    }

    prod = (uint32_t)s08 * (uint32_t)ebp;
    mask = (prod >> 31) ? 0xffu : 0u;
    *(int32_t *)(frame + 0x18) = *(int32_t *)(frame + 0x0c);
    scaled = sar_32_exact((int32_t)(prod + mask), 8);
    *(int32_t *)(frame + 0x1c) = scaled;

    *(uint32_t *)(frame + 0x04) = *(uint32_t *)(self + 0x10);
    obj = *(uint32_t *)(self + 0x6c);
    vt = *(uint32_t **)(uintptr_t)obj;
    CALL_THIS(vt[0], (void *)(uintptr_t)obj, (void *)(frame + 0x04));

    idx = *(uint32_t *)(frame + 0x04);
    vt = *(uint32_t **)(self + 0x1c);
    CALL_THIS(vt[2], (void *)(self + 0x1c), idx, 0xffffffffu);

    base = *(uint32_t *)(self + 0x44);
    idx = *(uint32_t *)(frame + 0x04);
    *(uint32_t *)(uintptr_t)(base + idx * 4u) = 0;

    half1c = div2_trunc(*(int32_t *)(frame + 0x1c));
    half08 = div2_trunc(*(int32_t *)(frame + 0x08));
    arg3 = (int32_t)((uint32_t)*(int32_t *)(frame + 0x14)
                     - (uint32_t)half08
                     - (uint32_t)half1c);

    half18 = div2_trunc(*(int32_t *)(frame + 0x18));
    ebx = (int32_t)((uint32_t)ebx - (uint32_t)half18);

    idx = *(uint32_t *)(frame + 0x04);
    base = *(uint32_t *)(self + 0x7c);
    obj = *(uint32_t *)(uintptr_t)(base + idx * 8u + 4u);

    vt = *(uint32_t **)arg;
    result = CALL_THIS(vt[19], arg,
                       (void *)(uintptr_t)obj,
                       (uint32_t)ebx,
                       (uint32_t)arg3,
                       0u,
                       (void *)(frame + 0x18),
                       0u);
    return result;
}
