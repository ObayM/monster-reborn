#include "../decomp.h"

/* Processes the queue entries, clears their slots, then handles the selected entry. */
GAME_FN(0x48e0b0, THISCALL, uint32_t, TutorialMenu_DrawItems, (uint8_t *self, uint8_t *param)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    if (*(int32_t *)(self + 0x18) > 0) {
        *(uint32_t *)(frame + 0x14) = 8u;
        uint32_t cnt = 0u;
        do {
            uint8_t *arr24 = *(uint8_t **)(self + 0x24);
            uint32_t off = *(uint32_t *)(frame + 0x14);
            cnt += 1u;
            int32_t val = *(int32_t *)(arr24 + off + 4u);
            uint8_t *obj1 = *(uint8_t **)(self + 0x6c);
            *(uint32_t *)(frame + 0x1c) = cnt;
            *(uint32_t *)(frame + 0x10) = cnt;

            uint32_t *vtbl1 = *(uint32_t **)obj1;
            CALL_THIS(vtbl1[0], obj1, frame + 0x10);

            uint32_t idx = *(uint32_t *)(frame + 0x10);
            uint8_t *obj2 = self + 0x1c;
            uint32_t *vtbl2 = *(uint32_t **)obj2;
            CALL_THIS(vtbl2[2], obj2, idx, 0xffffffffu);

            uint8_t *arr44 = *(uint8_t **)(self + 0x44);
            uint32_t idx2 = *(uint32_t *)(frame + 0x10);
            *(uint32_t *)(arr44 + idx2 * 4u) = 0u;

            uint32_t *vtblP = *(uint32_t **)param;
            int32_t q = val / 1000;
            int32_t r = val % 1000;
            *(uint32_t *)(frame + 0x18) = (uint32_t)vtblP;

            uint8_t *arr7c = *(uint8_t **)(self + 0x7c);
            uint32_t idx3 = *(uint32_t *)(frame + 0x10);
            uint32_t arg0 = *(uint32_t *)(arr7c + idx3 * 8u + 4u);
            CALL_THIS(vtblP[3], param, arg0, (uint32_t)q, (uint32_t)r, 0u, 0u, 0u);

            off += 8u;
            *(uint32_t *)(frame + 0x14) = off;
            cnt = *(uint32_t *)(frame + 0x1c);
        } while ((int32_t)cnt < *(int32_t *)(self + 0x18));
    }

    int32_t selected = *(int32_t *)(self + 0x10);
    if (selected >= 0) {
        int32_t count = *(int32_t *)(self + 0x18);
        if (selected <= count) {
            uint32_t sel = (uint32_t)selected + (uint32_t)count + 1u;
            uint8_t *arr24 = *(uint8_t **)(self + 0x24);
            *(uint32_t *)(frame + 0x24) = sel;
            int32_t val = *(int32_t *)(arr24 + sel * 8u + 4u);

            uint8_t *obj1 = *(uint8_t **)(self + 0x6c);
            uint32_t *vtbl1 = *(uint32_t **)obj1;
            CALL_THIS(vtbl1[0], obj1, frame + 0x24);

            uint32_t idx = *(uint32_t *)(frame + 0x24);
            uint8_t *obj2 = self + 0x1c;
            uint32_t *vtbl2 = *(uint32_t **)obj2;
            CALL_THIS(vtbl2[2], obj2, idx, 0xffffffffu);

            uint8_t *arr44 = *(uint8_t **)(self + 0x44);
            uint32_t idx2 = *(uint32_t *)(frame + 0x24);
            *(uint32_t *)(arr44 + idx2 * 4u) = 0u;

            int32_t q = val / 1000;
            int32_t r = val % 1000;
            uint8_t *arr7c = *(uint8_t **)(self + 0x7c);
            uint32_t *vtblP = *(uint32_t **)param;
            uint32_t idx3 = *(uint32_t *)(frame + 0x24);
            uint32_t arg0 = *(uint32_t *)(arr7c + idx3 * 8u + 4u);
            return CALL_THIS(vtblP[3], param, arg0, (uint32_t)q, (uint32_t)r, 0u, 0u, 0u);
        }
    }

    return (uint32_t)selected;
}
