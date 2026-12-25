#include "../decomp.h"

/* Handles mode-specific object updates after querying helper outputs. */
GAME_FN(0x4744a0, THISCALL, void, NoticeWindow_Draw, (uint8_t *self, uint8_t *arg)) {
    uint8_t *frame;
    uint8_t *obj10;
    uint8_t *elem;
    uint32_t obj60, base, idx, objid, a0, a4;
    uint32_t s14, s18, s1c, sum_a0, sum_a4;
    uint32_t count_index;
    uint32_t *vt60;
    uint32_t *vt10;
    uint32_t *vtarg;
    int32_t count;
    int32_t i;

    if (FIELD(uint32_t, self, 0xbc) == 1) {
        return;
    }

    frame = (uint8_t *)guest_frame();

    CALL(Panel_GetOpeningRect, self,
              (uint32_t)(uintptr_t)(frame + 0x18),
              (uint32_t)(uintptr_t)(frame + 0x28),
              (uint32_t)(uintptr_t)(frame + 0x20),
              (uint32_t)(uintptr_t)(frame + 0x14));

    switch (FIELD(uint32_t, self, 0xc4)) {
    case 1:
    case 3:
    case 5: {
        *(uint32_t *)(frame + 0x10) = FIELD(uint32_t, self, 0xbc);
        obj60 = FIELD(uint32_t, self, 0x60);
        vt60 = *(uint32_t **)(uintptr_t)obj60;
        CALL_THIS(vt60[0], (uint32_t)(uintptr_t)obj60,
                  (uint32_t)(uintptr_t)(frame + 0x10));

        idx = *(uint32_t *)(frame + 0x10);
        obj10 = self + 0x10;
        vt10 = *(uint32_t **)obj10;
        CALL_THIS(vt10[2], (uint32_t)(uintptr_t)obj10, idx, 0xffffffffu);

        base = FIELD(uint32_t, self, 0x38);
        idx = *(uint32_t *)(frame + 0x10);
        *(uint32_t *)(uintptr_t)(base + idx * 4u) = 0;

        s1c = ORIG_STACK(uint32_t, 0x1c);
        s14 = ORIG_STACK(uint32_t, 0x14);
        sum_a4 = FIELD(uint32_t, self, 0xa4) + s1c;
        s18 = ORIG_STACK(uint32_t, 0x18);
        sum_a0 = FIELD(uint32_t, self, 0xa0) + s18;
        idx = ORIG_STACK(uint32_t, 0x10);
        objid = *(uint32_t *)(uintptr_t)(
            FIELD(uint32_t, self, 0x70) + idx * 8u + 4u);
        vtarg = *(uint32_t **)arg;

        CALL_THIS(vtarg[4], (uint32_t)(uintptr_t)arg,
                  objid, sum_a0, sum_a4, s14,
                  (uint32_t)(uintptr_t)(frame + 0x28),
                  (uint32_t)(uintptr_t)(frame + 0x20),
                  0u);
        return;
    }
    case 2: {
        *(uint32_t *)(frame + 0x10) = FIELD(uint32_t, self, 0xbc);
        obj60 = FIELD(uint32_t, self, 0x60);
        vt60 = *(uint32_t **)(uintptr_t)obj60;
        CALL_THIS(vt60[0], (uint32_t)(uintptr_t)obj60,
                  (uint32_t)(uintptr_t)(frame + 0x10));

        idx = *(uint32_t *)(frame + 0x10);
        obj10 = self + 0x10;
        vt10 = *(uint32_t **)obj10;
        CALL_THIS(vt10[2], (uint32_t)(uintptr_t)obj10, idx, 0xffffffffu);

        base = FIELD(uint32_t, self, 0x38);
        idx = *(uint32_t *)(frame + 0x10);
        *(uint32_t *)(uintptr_t)(base + idx * 4u) = 0;

        a4 = FIELD(uint32_t, self, 0xa4);
        a0 = FIELD(uint32_t, self, 0xa0);
        vtarg = *(uint32_t **)arg;
        idx = *(uint32_t *)(frame + 0x10);
        objid = *(uint32_t *)(uintptr_t)(
            FIELD(uint32_t, self, 0x70) + idx * 8u + 4u);

        CALL_THIS(vtarg[2], (uint32_t)(uintptr_t)arg,
                  objid, a0, a4, 0u, 0u, 0u);

        count_index = FIELD(uint32_t, self, 0xbc) +
                      FIELD(uint32_t, self, 0x1bc) * 4u;
        count = *(int32_t *)(uintptr_t)(0x5ebf8cu + count_index * 4u);
        if (count <= 0) {
            return;
        }

        i = 0;
        elem = self + 0xf0;
        for (;;) {
            vt10 = *(uint32_t **)elem;
            CALL_THIS(vt10[3], (uint32_t)(uintptr_t)elem,
                      (uint32_t)(uintptr_t)arg);
            i++;
            elem += 0xc8;

            count_index = FIELD(uint32_t, self, 0xbc) +
                          FIELD(uint32_t, self, 0x1bc) * 4u;
            count = *(int32_t *)(uintptr_t)(0x5ebf8cu + count_index * 4u);
            if (!(i < count)) {
                break;
            }
        }
        return;
    }
    default:
        return;
    }
}
