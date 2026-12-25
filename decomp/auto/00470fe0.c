#include "../decomp.h"

/* computes a clamped selector from the embedded object and the 16-byte entry list */
static int32_t sub_470fe0_count(uint8_t *self) {
    uint32_t start = FIELD(uint32_t, self, 0xdc8);
    if (start == 0) {
        return 0;
    }
    return ((int32_t)(FIELD(uint32_t, self, 0xdcc) - start)) >> 4;
}

static int32_t sub_470fe0_q(uint8_t *self, uint8_t *frame) {
    uint32_t coord = *(volatile uint32_t *)(frame + 0x10);
    uint32_t t = coord - FIELD(uint32_t, self, 0x270) - 0x4c;
    return (int32_t)t / 17;
}

GAME_FN(0x470fe0, THISCALL, int32_t, ListScreen_RowAtPointer, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t obj = FIELD(uint32_t, self, 0x9c);
    uint32_t vtbl = FIELD(uint32_t, (uint8_t *)obj, 0);
    uint32_t fn = FIELD(uint32_t, (uint8_t *)vtbl, 4);

    CALL_THIS(fn, obj, (void *)(frame + 0x14), (void *)(frame + 0x10));

    int32_t count = sub_470fe0_count(self);

    uint8_t *edi = self + 0xf0;
    uint32_t v = FIELD(uint32_t, edi, 0);
    uint32_t vfn = FIELD(uint32_t, (uint8_t *)v, 0x2c);
    int32_t vret = (int32_t)CALL_THIS(vfn, edi);

    int32_t eax = sub_470fe0_q(self, frame) + vret;
    int32_t ebx = count - 1;

    if (eax < ebx) {
        v = FIELD(uint32_t, edi, 0);
        vfn = FIELD(uint32_t, (uint8_t *)v, 0x2c);
        vret = (int32_t)CALL_THIS(vfn, edi);
        eax = sub_470fe0_q(self, frame) + vret;
    } else {
        eax = sub_470fe0_count(self) - 1;
    }

    if (eax <= 0) {
        return 0;
    }

    count = sub_470fe0_count(self);

    v = FIELD(uint32_t, edi, 0);
    vfn = FIELD(uint32_t, (uint8_t *)v, 0x2c);
    vret = (int32_t)CALL_THIS(vfn, edi);

    eax = sub_470fe0_q(self, frame) + vret;
    ebx = count - 1;

    if (eax < ebx) {
        v = FIELD(uint32_t, edi, 0);
        vfn = FIELD(uint32_t, (uint8_t *)v, 0x2c);
        vret = (int32_t)CALL_THIS(vfn, edi);
        return sub_470fe0_q(self, frame) + vret;
    }

    if (FIELD(uint32_t, self, 0xdc8) == 0) {
        return -1;
    }
    return sub_470fe0_count(self) - 1;
}
