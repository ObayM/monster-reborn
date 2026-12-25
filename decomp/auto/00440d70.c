#include "../decomp.h"

/* scans nearby objects around a candidate point and records the first valid match */
GAME_FN(0x440d70, THISCALL, void, CoinDialog_HandleInput, (uint8_t *self, uint8_t *param2)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t vt, mgr, mgr_vt, idx, e8_vt, arr110, base148, obj, obj_vt;
    uint32_t res, sel_idx;
    int32_t denom, quotient, offset, index, baseX, factor;
    int32_t halfWidth, centerY, halfQ, q, left, right;
    int32_t halfHeight, top, bottom, arg1, arg2;

    vt = FIELD(uint32_t, param2, 0x00);
    CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vt, 0x04), param2,
              (uint32_t *)(frame + 0x10), (uint32_t *)(frame + 0x0c));

    FIELD(uint32_t, self, 0x174) = 0xffffffffu;
    vt = FIELD(uint32_t, self, 0x00);
    if ((uint8_t)CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vt, 0x18), self) != 0) {
        FIELD(uint32_t, frame, 0x00) = 0;

        mgr = FIELD(uint32_t, self, 0x138);
        mgr_vt = FIELD(uint32_t, (void *)(uintptr_t)mgr, 0x00);
        CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)mgr_vt, 0x00),
                  (void *)(uintptr_t)mgr, (uint32_t *)(frame + 0x00));

        idx = FIELD(uint32_t, frame, 0x00);
        e8_vt = FIELD(uint32_t, self, 0xe8);
        CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)e8_vt, 0x08),
                  (void *)(self + 0xe8), idx, 0xffffffffu);

        arr110 = FIELD(uint32_t, self, 0x110);
        FIELD(uint32_t, (void *)(uintptr_t)arr110, idx * 4u) = 0;

        base148 = FIELD(uint32_t, self, 0x148);
        obj = FIELD(uint32_t, (void *)(uintptr_t)base148, idx * 8u + 4u);
        obj_vt = FIELD(uint32_t, (void *)(uintptr_t)obj, 0x00);
        CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)obj_vt, 0x38),
                  (void *)(uintptr_t)obj,
                  (uint32_t *)(frame + 0x04), (uint32_t *)(frame + 0x18));

        mgr = FIELD(uint32_t, self, 0xf0);
        denom = (int32_t)FIELD(uint32_t, (void *)(uintptr_t)mgr, 0x04);
        quotient = (int32_t)FIELD(uint32_t, frame, 0x04) / denom;

        FIELD(uint32_t, frame, 0x08) = 0;
        FIELD(uint32_t, frame, 0x14) = 0;
        FIELD(uint32_t, frame, 0x04) = (uint32_t)quotient;

        for (;;) {
            offset = (int32_t)FIELD(uint32_t, frame, 0x14);
            index = (int32_t)FIELD(uint32_t, frame, 0x08);

            baseX = (int32_t)((uint32_t)FIELD(uint32_t, self, 0x1c) +
                              (uint32_t)offset - 50u);
            halfWidth = (int32_t)FIELD(uint32_t, self, 0x30) / 2;
            centerY = (int32_t)((uint32_t)halfWidth +
                                FIELD(uint32_t, self, 0x20) - 25u);
            factor = (index != 0 ? 7 : 0) + 6;
            q = (int32_t)FIELD(uint32_t, frame, 0x04);
            halfQ = q / 2;
            left = (int32_t)((uint32_t)baseX - (uint32_t)halfQ);
            right = (int32_t)((uint32_t)baseX + (uint32_t)halfQ);

            FIELD(uint32_t, frame, 0x28) = (uint32_t)centerY;

            if ((int32_t)FIELD(uint32_t, frame, 0x10) >= left &&
                (int32_t)FIELD(uint32_t, frame, 0x10) < right) {
                halfHeight = (int32_t)FIELD(uint32_t, frame, 0x18) / 2;
                top = (int32_t)((uint32_t)centerY - (uint32_t)halfHeight);
                bottom = (int32_t)((uint32_t)centerY + (uint32_t)halfHeight);

                if ((int32_t)FIELD(uint32_t, frame, 0x0c) >= top &&
                    (int32_t)FIELD(uint32_t, frame, 0x0c) < bottom) {
                    FIELD(uint32_t, frame, 0x00) = 0;

                    mgr = FIELD(uint32_t, self, 0x138);
                    mgr_vt = FIELD(uint32_t, (void *)(uintptr_t)mgr, 0x00);
                    CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)mgr_vt, 0x00),
                              (void *)(uintptr_t)mgr, (uint32_t *)(frame + 0x00));

                    idx = FIELD(uint32_t, frame, 0x00);
                    e8_vt = FIELD(uint32_t, self, 0xe8);
                    CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)e8_vt, 0x08),
                              (void *)(self + 0xe8), idx, 0xffffffffu);

                    arr110 = FIELD(uint32_t, self, 0x110);
                    FIELD(uint32_t, (void *)(uintptr_t)arr110, idx * 4u) = 0;

                    base148 = FIELD(uint32_t, self, 0x148);
                    obj = FIELD(uint32_t, (void *)(uintptr_t)base148, idx * 8u + 4u);
                    FIELD(uint32_t, frame, 0x1c) = obj;
                    obj_vt = FIELD(uint32_t, (void *)(uintptr_t)obj, 0x00);
                    FIELD(uint32_t, frame, 0x20) = obj_vt;

                    halfHeight = (int32_t)FIELD(uint32_t, frame, 0x18) / 2;
                    arg2 = (int32_t)((uint32_t)FIELD(uint32_t, frame, 0x0c) +
                                     (uint32_t)halfHeight -
                                     FIELD(uint32_t, frame, 0x28));

                    q = (int32_t)FIELD(uint32_t, frame, 0x04);
                    arg1 = (int32_t)((uint32_t)factor * (uint32_t)q +
                                     (uint32_t)(q / 2) -
                                     (uint32_t)baseX +
                                     FIELD(uint32_t, frame, 0x10));

                    obj_vt = FIELD(uint32_t, frame, 0x20);
                    res = CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)obj_vt, 0x6c),
                                    (void *)(uintptr_t)obj, arg1, arg2);

                    if (res != 0) {
                        sel_idx = FIELD(uint32_t, frame, 0x08);
                        FIELD(uint32_t, self, 0x174) = sel_idx;

                        vt = FIELD(uint32_t, param2, 0x00);
                        if ((uint8_t)CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vt, 0x2c),
                                               param2) != 0 ||
                            (uint8_t)CALL(Keys_IsPressed,
                                               (void *)(uintptr_t)(uint32_t)Keys_Object,
                                               6) != 0) {
                            FIELD(uint8_t, self, 0x19) = 1;
                            FIELD(uint32_t, self, 0x10) = sel_idx;

                            vt = FIELD(uint32_t, param2, 0x00);
                            CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vt, 0x18), param2);
                            CALL(Sound_PlayMenu, 1);
                        }
                    }
                }
            }

            offset = (int32_t)((uint32_t)FIELD(uint32_t, frame, 0x14) + 0x64u);
            index = (int32_t)((uint32_t)FIELD(uint32_t, frame, 0x08) + 1u);
            FIELD(uint32_t, frame, 0x08) = (uint32_t)index;
            FIELD(uint32_t, frame, 0x14) = (uint32_t)offset;
            if (offset >= 0xc8) {
                break;
            }
        }
    }
}
