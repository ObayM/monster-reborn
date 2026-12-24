#include "../decomp.h"

static int32_t Sar32_451fb0(int32_t value, unsigned count) {
    uint32_t u = (uint32_t)value;
    if (u & 0x80000000u) {
        return (int32_t)((u >> count) | (~0u << (32u - count)));
    }
    return (int32_t)(u >> count);
}

/* updates a transformed effect/position through the global manager */
GAME_FN(0x451fb0, THISCALL, void, sub_451fb0, (uint32_t self, uint32_t target)) {
    uint32_t esi = GAME_VAR(uint32_t, 0x005f329c);
    if (esi == 0) {
        return;
    }

    uint8_t *frame = (uint8_t *)guest_frame();

    int32_t raw = FIELD(int32_t, (void *)self, 0x10);
    uint32_t idx = (uint32_t)(raw / 2) & 0x1ffu;
    int32_t alpha = (&GAME_VAR(int32_t, 0x00a52ee8))[idx];
    alpha = Sar32_451fb0(alpha, 8);
    if (alpha > 0xff) {
        alpha = 0xff;
    }
    uint32_t scale = (uint32_t)raw << 8;

    uint32_t obj50 = FIELD(uint32_t, (void *)esi, 0x50);
    *(volatile uint32_t *)(frame + 0x08) = 0;
    uint32_t obj50_vt = FIELD(uint32_t, (void *)obj50, 0);
    CALL_THIS(FIELD(uint32_t, (void *)obj50_vt, 0), (void *)obj50,
              (uint32_t)(frame + 0x08));

    uint32_t slot0 = *(volatile uint32_t *)(frame + 0x08);
    uint32_t esi_vt = FIELD(uint32_t, (void *)esi, 0);
    CALL_THIS(FIELD(uint32_t, (void *)esi_vt, 0x08), (void *)esi,
              slot0, 0xffffffffu);

    uint32_t arr1 = FIELD(uint32_t, (void *)esi, 0x28);
    slot0 = *(volatile uint32_t *)(frame + 0x08);
    FIELD(uint32_t, (void *)arr1, slot0 * 4u) = 0;

    uint32_t entries1 = FIELD(uint32_t, (void *)esi, 0x60);
    uint32_t obj = FIELD(uint32_t, (void *)entries1, slot0 * 8u + 4u);
    uint32_t obj_vt = FIELD(uint32_t, (void *)obj, 0);
    CALL_THIS(FIELD(uint32_t, (void *)obj_vt, 0x38), (void *)obj,
              (uint32_t)(frame + 0x0c), (uint32_t)(frame + 0x10));

    int32_t a4 = *(volatile int32_t *)(frame + 0x0c);
    int32_t a8 = *(volatile int32_t *)(frame + 0x10);
    uint32_t prod4 = (uint32_t)a4 * scale;
    uint32_t prod8 = (uint32_t)a8 * scale;

    esi = GAME_VAR(uint32_t, 0x005f329c);
    *(volatile uint32_t *)(frame + 0x08) = 0;
    int32_t c = Sar32_451fb0((int32_t)prod4, 16);
    int32_t d = Sar32_451fb0((int32_t)prod8, 16);
    *(volatile int32_t *)(frame + 0x14) = c;
    *(volatile int32_t *)(frame + 0x18) = d;

    uint32_t obj50b = FIELD(uint32_t, (void *)esi, 0x50);
    uint32_t obj50b_vt = FIELD(uint32_t, (void *)obj50b, 0);
    CALL_THIS(FIELD(uint32_t, (void *)obj50b_vt, 0), (void *)obj50b,
              (uint32_t)(frame + 0x08));

    slot0 = *(volatile uint32_t *)(frame + 0x08);
    uint32_t esi_vt2 = FIELD(uint32_t, (void *)esi, 0);
    CALL_THIS(FIELD(uint32_t, (void *)esi_vt2, 0x08), (void *)esi,
              slot0, 0xffffffffu);

    uint32_t arr2 = FIELD(uint32_t, (void *)esi, 0x28);
    uint32_t idx2 = *(volatile uint32_t *)(frame + 0x08);
    FIELD(uint32_t, (void *)arr2, idx2 * 4u) = 0;

    int32_t local_c = *(volatile int32_t *)(frame + 0x14);
    int32_t local_10 = *(volatile int32_t *)(frame + 0x18);
    uint32_t arg3 = FIELD(uint32_t, (void *)self, 0x18) - (uint32_t)(local_10 / 2);
    uint32_t arg2 = FIELD(uint32_t, (void *)self, 0x14) - (uint32_t)(local_c / 2);

    uint32_t entries2 = FIELD(uint32_t, (void *)esi, 0x60);
    uint32_t obj2 = FIELD(uint32_t, (void *)entries2, idx2 * 8u + 4u);
    uint32_t target_vt = FIELD(uint32_t, (void *)target, 0);

    CALL_THIS(FIELD(uint32_t, (void *)target_vt, 0x20), (void *)target,
              obj2, arg2, arg3, (uint32_t)alpha, 0u,
              (uint32_t)(frame + 0x14), 0u);
}
