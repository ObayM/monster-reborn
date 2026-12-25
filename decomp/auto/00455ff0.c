#include "../decomp.h"

static int32_t sar8_455ff0(int32_t x) {
    return (int32_t)(((uint32_t)x >> 8) | ((x < 0) ? 0xff000000u : 0u));
}

/* updates a counter, activates two effect entries, queries positions, and invokes a callback */
GAME_FN(0x455ff0, THISCALL, uint32_t, SpinLabel_Draw, (uint32_t self, uint32_t param)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t esi = self + 0x14;
    uint32_t idx;
    uint32_t obj;
    uint32_t vt;
    uint32_t ctr;
    int32_t ang;

    *(uint32_t *)(frame + 0xc) = 0;
    *(uint32_t *)(self + 0x10) = (*(uint32_t *)(self + 0x10) + 4) & 0xff;

    obj = *(uint32_t *)(esi + 0x50);
    vt = *(uint32_t *)obj;
    CALL_THIS(*(uint32_t *)vt, obj, (uint32_t)(frame + 0xc));

    idx = *(uint32_t *)(frame + 0xc);
    vt = *(uint32_t *)esi;
    CALL_THIS(*(uint32_t *)(vt + 8), esi, idx, 0xffffffffu);
    *(uint32_t *)(*(uint32_t *)(esi + 0x28) + idx * 4) = 0;

    obj = *(uint32_t *)(*(uint32_t *)(esi + 0x60) + idx * 8 + 4);
    vt = *(uint32_t *)obj;
    CALL_THIS(*(uint32_t *)(vt + 0x38), obj,
              (uint32_t)(frame + 0x14), (uint32_t)(frame + 0x10));

    ctr = *(uint32_t *)(self + 0x10);
    ang = 0x100;
    if (ctr < 0x40) {
        uint32_t e = (ctr + ctr - 0x80u) & 0x1ffu;
        ang = sar8_455ff0(*(int32_t *)(ADDR(Math_Cosines) + e * 4));
    } else if (ctr > 0xc0) {
        uint32_t e = (ctr + ctr + 0x80u) & 0x1ffu;
        ang = sar8_455ff0(*(int32_t *)(ADDR(Math_Cosines) + e * 4));
    }

    *(uint32_t *)(frame + 0xc) = 0;

    obj = *(uint32_t *)(esi + 0x50);
    vt = *(uint32_t *)obj;
    CALL_THIS(*(uint32_t *)vt, obj, (uint32_t)(frame + 0xc));

    idx = *(uint32_t *)(frame + 0xc);
    vt = *(uint32_t *)esi;
    CALL_THIS(*(uint32_t *)(vt + 8), esi, idx, 0xffffffffu);
    *(uint32_t *)(*(uint32_t *)(esi + 0x28) + idx * 4) = 0;

    obj = *(uint32_t *)(*(uint32_t *)(esi + 0x60) + idx * 8 + 4);
    vt = *(uint32_t *)param;
    return CALL_THIS(*(uint32_t *)(vt + 0x48), param, obj,
                     0x314u - *(uint32_t *)(frame + 0x14),
                     0x24cu - *(uint32_t *)(frame + 0x10),
                     (uint32_t)ang, 0u, 0u, 0u);
}
