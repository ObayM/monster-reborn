#include "../decomp.h"

/* lays out and renders the elements described by the object's state */
GAME_FN(0x48c5b0, THISCALL, void, Balloon_Draw, (uint8_t *self, uint8_t *inObj))
{
    uint8_t *frame = (uint8_t *)guest_frame();

    if (FIELD(uint8_t, self, 0x10) == 0)
        return;

    uint8_t *a4 = self + 0xa4;
    uint32_t vt = FIELD(uint32_t, a4, 0);
    uint32_t obj = CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt, 0x08), a4);
    uint32_t vto = FIELD(uint32_t, (uint8_t *)(uintptr_t)obj, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vto, 0x38),
              (uint8_t *)(uintptr_t)obj,
              (uint32_t *)(frame + 0x14), (uint32_t *)(frame + 0x10));

    int32_t s10 = FIELD(int32_t, frame, 0x10);
    uint8_t *p20 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x20);
    uint32_t cnt = 0;
    if (s10 > FIELD(int32_t, p20, 0x0c)) cnt++;
    if (s10 > FIELD(int32_t, p20, 0x04)) cnt++;
    FIELD(uint32_t, frame, 0x1c) = cnt;

    uint8_t *p68 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x68);
    uint32_t vt68 = FIELD(uint32_t, p68, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt68, 0x00), p68,
              (uint32_t *)(frame + 0x1c));

    uint8_t *obj18 = self + 0x18;
    uint32_t vt18 = FIELD(uint32_t, obj18, 0);
    uint32_t idx = FIELD(uint32_t, frame, 0x1c);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt18, 0x08), obj18,
              idx, 0xffffffffu);

    idx = FIELD(uint32_t, frame, 0x1c);
    uint8_t *arr40 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x40);
    FIELD(uint32_t, arr40, idx * 4) = 0;
    uint8_t *arr78 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x78);
    obj = FIELD(uint32_t, arr78, idx * 8 + 4);
    vto = FIELD(uint32_t, (uint8_t *)(uintptr_t)obj, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vto, 0x38),
              (uint8_t *)(uintptr_t)obj,
              (uint32_t *)(frame + 0x24), (uint32_t *)(frame + 0x18));

    FIELD(uint32_t, frame, 0x1c) = FIELD(uint32_t, self, 0xb8);
    FIELD(uint32_t, frame, 0x20) = cnt;
    int32_t edi = FIELD(int32_t, self, 0xbc) - FIELD(int32_t, frame, 0x18) / 2;

    p68 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x68);
    vt68 = FIELD(uint32_t, p68, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt68, 0x00), p68,
              (uint32_t *)(frame + 0x20));

    idx = FIELD(uint32_t, frame, 0x20);
    vt18 = FIELD(uint32_t, obj18, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt18, 0x08), obj18,
              idx, 0xffffffffu);

    idx = FIELD(uint32_t, frame, 0x20);
    arr40 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x40);
    FIELD(uint32_t, arr40, idx * 4) = 0;
    arr78 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x78);
    obj = FIELD(uint32_t, arr78, idx * 8 + 4);
    uint32_t invt = FIELD(uint32_t, inObj, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)invt, 0x4c), inObj, obj,
              FIELD(uint32_t, frame, 0x1c), (uint32_t)edi, 0, 0, 0);

    uint32_t sel0 = FIELD(uint32_t, self, 0xc0);
    if ((int32_t)sel0 >= 0) {
        if ((int32_t)sel0 < 8) {
            FIELD(uint32_t, frame, 0x20) =
                (uint32_t)((int32_t)sel0 % 4) + 3;

            p68 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x68);
            vt68 = FIELD(uint32_t, p68, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt68, 0x00), p68,
                      (uint32_t *)(frame + 0x20));

            idx = FIELD(uint32_t, frame, 0x20);
            vt18 = FIELD(uint32_t, obj18, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt18, 0x08), obj18,
                      idx, 0xffffffffu);

            idx = FIELD(uint32_t, frame, 0x20);
            arr40 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x40);
            FIELD(uint32_t, arr40, idx * 4) = 0;
            arr78 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x78);
            obj = FIELD(uint32_t, arr78, idx * 8 + 4);
            vto = FIELD(uint32_t, (uint8_t *)(uintptr_t)obj, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vto, 0x38),
                      (uint8_t *)(uintptr_t)obj,
                      (uint32_t *)(frame + 0x14),
                      (uint32_t *)(frame + 0x10));

            uint32_t sel1 = FIELD(uint32_t, self, 0xc0);
            int32_t temp;
            if (sel1 & 2)
                temp = FIELD(int32_t, frame, 0x24) - 2;
            else
                temp = 2 - FIELD(int32_t, frame, 0x14);
            FIELD(int32_t, frame, 0x28) = temp;
            FIELD(uint32_t, frame, 0x20) =
                (uint32_t)((int32_t)sel1 % 4) + 3;

            p68 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x68);
            vt68 = FIELD(uint32_t, p68, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt68, 0x00), p68,
                      (uint32_t *)(frame + 0x20));

            idx = FIELD(uint32_t, frame, 0x20);
            vt18 = FIELD(uint32_t, obj18, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt18, 0x08), obj18,
                      idx, 0xffffffffu);

            idx = FIELD(uint32_t, frame, 0x20);
            arr40 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x40);
            FIELD(uint32_t, arr40, idx * 4) = 0;
            arr78 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x78);
            obj = FIELD(uint32_t, arr78, idx * 8 + 4);

            invt = FIELD(uint32_t, inObj, 0);
            uint32_t sel2 = FIELD(uint32_t, self, 0xc0);
            int32_t coord = ((sel2 & 1) ? 0x20 : -0x20)
                          + FIELD(int32_t, frame, 0x18) / 2
                          - FIELD(int32_t, frame, 0x10) / 2
                          + edi;
            int32_t arg2 = FIELD(int32_t, frame, 0x28)
                         + FIELD(int32_t, frame, 0x1c);
            FIELD(uint32_t, frame, 0x28) = invt;
            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)invt, 0x4c),
                      inObj, obj, (uint32_t)arg2, (uint32_t)coord, 0, 0, 0);
        } else {
            FIELD(uint32_t, frame, 0x20) = sel0;

            p68 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x68);
            vt68 = FIELD(uint32_t, p68, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt68, 0x00), p68,
                      (uint32_t *)(frame + 0x20));

            idx = FIELD(uint32_t, frame, 0x20);
            vt18 = FIELD(uint32_t, obj18, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt18, 0x08), obj18,
                      idx, 0xffffffffu);

            idx = FIELD(uint32_t, frame, 0x20);
            arr40 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x40);
            FIELD(uint32_t, arr40, idx * 4) = 0;
            arr78 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x78);
            obj = FIELD(uint32_t, arr78, idx * 8 + 4);
            vto = FIELD(uint32_t, (uint8_t *)(uintptr_t)obj, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vto, 0x38),
                      (uint8_t *)(uintptr_t)obj,
                      (uint32_t *)(frame + 0x14),
                      (uint32_t *)(frame + 0x10));

            uint32_t sel3 = FIELD(uint32_t, self, 0xc0);
            int32_t temp;
            if ((int32_t)sel3 > 8)
                temp = FIELD(int32_t, frame, 0x18) - 2;
            else
                temp = 2 - FIELD(int32_t, frame, 0x10);
            FIELD(int32_t, frame, 0x28) = temp;
            FIELD(uint32_t, frame, 0x20) = sel3;

            p68 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x68);
            vt68 = FIELD(uint32_t, p68, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt68, 0x00), p68,
                      (uint32_t *)(frame + 0x20));

            idx = FIELD(uint32_t, frame, 0x20);
            vt18 = FIELD(uint32_t, obj18, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt18, 0x08), obj18,
                      idx, 0xffffffffu);

            idx = FIELD(uint32_t, frame, 0x20);
            arr40 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x40);
            FIELD(uint32_t, arr40, idx * 4) = 0;
            arr78 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x78);
            obj = FIELD(uint32_t, arr78, idx * 8 + 4);

            invt = FIELD(uint32_t, inObj, 0);
            int32_t coord = FIELD(int32_t, frame, 0x24) / 2
                          - FIELD(int32_t, frame, 0x14) / 2
                          + FIELD(int32_t, frame, 0x1c);
            int32_t arg3 = FIELD(int32_t, frame, 0x28) + edi;
            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)invt, 0x4c),
                      inObj, obj, (uint32_t)coord, (uint32_t)arg3, 0, 0, 0);
        }
    }

    vt = FIELD(uint32_t, a4, 0);
    obj = CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt, 0x08), a4);
    vto = FIELD(uint32_t, (uint8_t *)(uintptr_t)obj, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vto, 0x38),
              (uint8_t *)(uintptr_t)obj,
              (uint32_t *)(frame + 0x14), (uint32_t *)(frame + 0x10));

    invt = FIELD(uint32_t, inObj, 0);
    int32_t coordC = FIELD(int32_t, frame, 0x18) / 2
                   - FIELD(int32_t, frame, 0x10) / 2
                   + edi;
    uint32_t arg2C = FIELD(uint32_t, frame, 0x1c) + 0x20;

    vt = FIELD(uint32_t, a4, 0);
    uint32_t obj2 = CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt, 0x08), a4);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)invt, 0x4c), inObj, obj2,
              arg2C, (uint32_t)coordC, 0, 0, 0);

    vt = FIELD(uint32_t, a4, 0);
    uint32_t flag = CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt, 0x14), a4);
    if ((flag & 0xff) == 0)
        return;

    if (FIELD(uint8_t, self, 0x11) == 0) {
        vt = FIELD(uint32_t, a4, 0);
        flag = CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt, 0x18), a4);
        if ((flag & 0xff) == 0)
            return;
    }

    FIELD(uint32_t, frame, 0x20) = 7;
    p68 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x68);
    vt68 = FIELD(uint32_t, p68, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt68, 0x00), p68,
              (uint32_t *)(frame + 0x20));

    idx = FIELD(uint32_t, frame, 0x20);
    vt18 = FIELD(uint32_t, obj18, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt18, 0x08), obj18,
              idx, 0xffffffffu);

    idx = FIELD(uint32_t, frame, 0x20);
    arr40 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x40);
    FIELD(uint32_t, arr40, idx * 4) = 0;
    arr78 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x78);
    obj = FIELD(uint32_t, arr78, idx * 8 + 4);
    vto = FIELD(uint32_t, (uint8_t *)(uintptr_t)obj, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vto, 0x38),
              (uint8_t *)(uintptr_t)obj,
              (uint32_t *)(frame + 0x14), (uint32_t *)(frame + 0x10));

    int32_t val14 = FIELD(int32_t, self, 0x14);
    FIELD(uint32_t, frame, 0x58) = 5;
    FIELD(uint32_t, frame, 0x5c) = 5;
    FIELD(uint32_t, frame, 0x60) = 5;
    FIELD(uint32_t, frame, 0x64) = 5;
    FIELD(uint32_t, frame, 0x68) = 5;

    int32_t idx12 = (val14 / 3) % 12;

    FIELD(uint32_t, frame, 0x3c) = 0;
    FIELD(uint32_t, frame, 0x40) = 0;
    FIELD(uint32_t, frame, 0x44) = 0;
    FIELD(uint32_t, frame, 0x48) = 1;
    FIELD(uint32_t, frame, 0x4c) = 2;
    FIELD(uint32_t, frame, 0x50) = 3;
    FIELD(uint32_t, frame, 0x54) = 4;

    FIELD(uint32_t, frame, 0x2c) = 0;
    FIELD(uint32_t, frame, 0x20) = 7;

    int32_t a = FIELD(int32_t, frame, 0x3c + idx12 * 4);
    int32_t s10v = FIELD(int32_t, frame, 0x10);
    int32_t prod1 = (int32_t)((uint32_t)a * (uint32_t)s10v);
    int32_t q1 = prod1 / 6;
    FIELD(int32_t, frame, 0x34) = FIELD(int32_t, frame, 0x14);
    FIELD(int32_t, frame, 0x30) = q1;
    int32_t prod2 = (int32_t)(((uint32_t)a + 1u) * (uint32_t)s10v);
    FIELD(int32_t, frame, 0x38) = prod2 / 6;

    p20 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x20);
    int32_t field3c = FIELD(int32_t, p20, 0x3c);

    p68 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x68);
    vt68 = FIELD(uint32_t, p68, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt68, 0x00), p68,
              (uint32_t *)(frame + 0x20));

    idx = FIELD(uint32_t, frame, 0x20);
    vt18 = FIELD(uint32_t, obj18, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt18, 0x08), obj18,
              idx, 0xffffffffu);

    idx = FIELD(uint32_t, frame, 0x20);
    arr40 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x40);
    FIELD(uint32_t, arr40, idx * 4) = 0;
    arr78 = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x78);
    obj = FIELD(uint32_t, arr78, idx * 8 + 4);

    invt = FIELD(uint32_t, inObj, 0);
    int32_t q1000 = field3c / 1000;
    int32_t rem1000 = field3c % 1000;
    int32_t arg3F = edi - rem1000 + FIELD(int32_t, frame, 0x18);
    int32_t arg2F = FIELD(int32_t, frame, 0x1c) - q1000
                  + FIELD(int32_t, frame, 0x24);

    CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)invt, 0x4c), inObj, obj,
              (uint32_t)arg2F, (uint32_t)arg3F,
              (uint32_t *)(frame + 0x2c), 0, 0);
}
