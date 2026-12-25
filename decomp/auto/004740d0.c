#include "../decomp.h"

/* refreshes the active deck/board slots and clears the selected slot */
GAME_FN(0x4740d0, THISCALL, void, NoticeWindow_ShowButtons, (uint8_t *self)) {
    uint32_t e0 = *(uint32_t *)(self + 0xe0);
    uint32_t e4 = *(uint32_t *)(self + 0xe4);
    uint32_t new_end = CALL(Vector_AssignRefs, e4, e4, e0);
    uint32_t old_end = *(uint32_t *)(self + 0xe4);
    CALL(Vector_DestroyRefs, new_end, old_end);
    *(uint32_t *)(self + 0xe4) = new_end;

    uint32_t base_idx = *(uint32_t *)(self + 0xbc) + *(uint32_t *)(self + 0x1bc) * 4u;
    int32_t count = *(int32_t *)(0x5ebf8c + base_idx * 4u);

    if (count > 0) {
        int32_t i = 0;
        uint8_t *item = self + 0xf0;

        do {
            uint32_t r590 = CALL(Panel_GetMouse, self);

            uint32_t ti = *(uint32_t *)(self + 0xbc)
                        + *(uint32_t *)(self + 0x1bc) * 4u
                        + (uint32_t)i;
            uint32_t val = *(uint32_t *)(0x5ebf90 + ti * 4u);
            CALL(Button_Load, item, val, 0x5db008u, r590, 0u, 0u);

            uint32_t ptr = *(uint32_t *)(item + 0x18);
            int32_t t = *(int32_t *)(ptr + 4);
            int32_t q = t / 1000;
            int32_t rem = t % 1000;
            int32_t x = q + *(int32_t *)(self + 0xa0);
            int32_t y = rem + *(int32_t *)(self + 0xa4);

            uint32_t vtbl = *(uint32_t *)(item);
            CALL_THIS(*(uint32_t *)(vtbl + 0x10), item, (uint32_t)x, (uint32_t)y);

            *(uint32_t *)(item + 0x0c) = 0xbbcu;
            *(uint8_t *)(item + 0xc3) = 1;
            CALL(Panel_AddButton, self, item);
            *(uint8_t *)(item + 0x04) = 0;

            i++;
            item += 0xc8;
            base_idx = *(uint32_t *)(self + 0xbc) + *(uint32_t *)(self + 0x1bc) * 4u;
            count = *(int32_t *)(0x5ebf8c + base_idx * 4u);
        } while (i < count);
    }

    int32_t sel = *(int32_t *)(0x5ebf94 + *(uint32_t *)(self + 0x1bc) * 16u);
    if (sel != -1) {
        uint8_t *item = self + 0xf0 + (uint32_t)sel * 0xc8u;
        uint32_t idx = 0;

        uint32_t obj1 = *(uint32_t *)(item + 0x60);
        uint32_t vt1 = *(uint32_t *)(obj1);
        CALL_THIS(*(uint32_t *)vt1, obj1, (uint32_t)&idx);

        uint32_t vt2 = *(uint32_t *)(item + 0x10);
        CALL_THIS(*(uint32_t *)(vt2 + 0x08), item + 0x10, idx, 0xffffffffu);

        uint32_t arr38 = *(uint32_t *)(item + 0x38);
        *(uint32_t *)(arr38 + idx * 4u) = 0;

        uint32_t arr70 = *(uint32_t *)(item + 0x70);
        uint32_t obj3 = *(uint32_t *)(arr70 + idx * 8u + 4u);
        uint32_t vt3 = *(uint32_t *)(obj3);

        int32_t out1;
        int32_t out2;
        CALL_THIS(*(uint32_t *)(vt3 + 0x38), obj3,
                  (uint32_t)&out1, (uint32_t)&out2);

        int32_t px = *(int32_t *)(item + 0xac) + out1 / 2;
        int32_t py = *(int32_t *)(item + 0xb4) + out2 / 2;
        CALL(PointerGlide_Start, Pointer_Object,
                  (uint32_t)px, (uint32_t)py);
    }
}
