#include "../decomp.h"

/* Processes queued timer entries, clears their slots, then handles the selected entry. */
GAME_FN(0x48e0b0, THISCALL, uint32_t, sub_48e0b0, (uint8_t *self, uint8_t *param)) {
    if (*(int32_t *)(self + 0x18) > 0) {
        uint32_t off = 8;
        uint32_t cnt = 0;
        do {
            uint8_t *arr24 = *(uint8_t **)(self + 0x24);
            cnt += 1u;
            int32_t val = *(int32_t *)(arr24 + off + 4);
            uint32_t idx = cnt;

            uint8_t *obj1 = *(uint8_t **)(self + 0x6c);
            uint32_t *vtbl1 = *(uint32_t **)obj1;
            CALL_THIS(vtbl1[0], obj1, &idx);

            uint8_t *obj2 = self + 0x1c;
            uint32_t *vtbl2 = *(uint32_t **)obj2;
            CALL_THIS(vtbl2[2], obj2, idx, 0xffffffffu);

            uint8_t *arr44 = *(uint8_t **)(self + 0x44);
            *(uint32_t *)(arr44 + idx * 4u) = 0;

            uint32_t *vtblP = *(uint32_t **)param;
            int32_t q = val / 1000;
            int32_t r = val % 1000;

            uint8_t *arr7c = *(uint8_t **)(self + 0x7c);
            uint32_t arg0 = *(uint32_t *)(arr7c + idx * 8u + 4u);
            CALL_THIS(vtblP[3], param, arg0, (uint32_t)q, (uint32_t)r, 0u, 0u, 0u);

            off += 8u;
        } while ((int32_t)cnt < *(int32_t *)(self + 0x18));
    }

    int32_t selected = *(int32_t *)(self + 0x10);
    if (selected >= 0) {
        int32_t count = *(int32_t *)(self + 0x18);
        if (selected <= count) {
            uint32_t sel = (uint32_t)selected + (uint32_t)count + 1u;

            uint8_t *arr24 = *(uint8_t **)(self + 0x24);
            int32_t val = *(int32_t *)(arr24 + sel * 8u + 4u);

            uint8_t *obj1 = *(uint8_t **)(self + 0x6c);
            uint32_t *vtbl1 = *(uint32_t **)obj1;
            CALL_THIS(vtbl1[0], obj1, &sel);

            uint8_t *obj2 = self + 0x1c;
            uint32_t *vtbl2 = *(uint32_t **)obj2;
            CALL_THIS(vtbl2[2], obj2, sel, 0xffffffffu);

            uint8_t *arr44 = *(uint8_t **)(self + 0x44);
            *(uint32_t *)(arr44 + sel * 4u) = 0;

            uint32_t *vtblP = *(uint32_t **)param;
            int32_t q = val / 1000;
            int32_t r = val % 1000;

            uint8_t *arr7c = *(uint8_t **)(self + 0x7c);
            uint32_t arg0 = *(uint32_t *)(arr7c + sel * 8u + 4u);
            return CALL_THIS(vtblP[3], param, arg0, (uint32_t)q, (uint32_t)r, 0u, 0u, 0u);
        }
    }

    return (uint32_t)selected;
}
