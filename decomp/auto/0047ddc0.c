#include "../decomp.h"

/* checks whether point (x, y) lies inside a rectangle derived from entry `idx` */
GAME_FN(0x47ddc0, THISCALL, uint8_t, CardAlbum_IsInButton, (uint8_t *self, int32_t x, int32_t y, int32_t idx)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *sub = self + 0x37c;
    int32_t packed = FIELD(int32_t, FIELD(uint8_t *, self, 0x384) + idx * 8, 4);
    uint8_t *o = FIELD(uint8_t *, sub, 0x50);
    uint8_t *obj;
    int32_t base, rem, end;

    FIELD(uint32_t, frame, 0x1c) = (uint32_t)idx;

    CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, o, 0), 0), o, (uint8_t *)(frame + 0x1c));

    idx = FIELD(int32_t, frame, 0x1c);

    CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, sub, 0), 8), sub, idx, -1);
    FIELD(uint32_t, FIELD(uint8_t *, sub, 0x28), idx * 4) = 0;

    obj = FIELD(uint8_t *, FIELD(uint8_t *, sub, 0x60) + idx * 8, 4);
    CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, obj, 0), 0x38), obj,
              (uint8_t *)(frame + 8), (uint8_t *)(frame + 0xc));

    base = packed / 1000;
    if (x < base) return 0;
    end = (int32_t)((uint32_t)base + (uint32_t)FIELD(int32_t, frame, 8));
    if (x >= end) return 0;

    rem = packed % 1000;
    if (y < rem) return 0;
    end = (int32_t)((uint32_t)rem + (uint32_t)FIELD(int32_t, frame, 0xc));
    if (y >= end) return 0;
    return 1;
}
