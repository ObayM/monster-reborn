#include "../decomp.h"

/* picks a frame of an animated strip and draws it in the grid cell for arg2, stretched by a sine pulse */
GAME_FN(0x47e490, THISCALL, uint32_t, sub_47e490, (uint8_t *self, uint32_t *arg1, int32_t arg2)) {
    int32_t col = arg2 % 10;
    int32_t row = arg2 / 10;

    uint32_t scale = 0x100u;
    uint32_t t = (GAME_VAR(uint32_t, 0x5f2fb4) * 4u) & 0xffu;
    if (t < 0x40u)
        scale = GAME_VAR(int32_t, 0xa52ee8u + ((t + t - 0x80u) & 0x1ffu) * 4u) >> 8;
    else if (t > 0xc0u)
        scale = GAME_VAR(int32_t, 0xa52ee8u + ((t + t + 0x80u) & 0x1ffu) * 4u) >> 8;

    int32_t cellW = GAME_VAR(int32_t, 0x5f3004);
    int32_t cellH = GAME_VAR(int32_t, 0x5f3008);
    uint8_t *strip = self + 0x37c;
    void *source = FIELD(void *, self, 0x3cc);

    uint32_t slot = 0xa;
    CALL_THIS((*(uint32_t **)source)[0], source, &slot);
    CALL_THIS((*(uint32_t **)strip)[2], strip, slot, 0xffffffffu);
    FIELD(uint32_t *, self, 0x3a4)[slot] = 0u;

    void *image = *(void **)(FIELD(uint8_t *, self, 0x3dc) + slot * 8u + 4u);
    int32_t width;
    CALL_THIS((*(uint32_t **)image)[14], image, &width, &arg2);   /* arg2's slot gets the height */

    int32_t frames = FIELD(int32_t, FIELD(uint8_t *, self, 0x384), 0x54);
    arg2 /= frames;
    uint32_t frame = (GAME_VAR(uint32_t, 0x5f2fb4) >> 2) % (uint32_t)frames;
    uint32_t rect[4];
    rect[0] = 0;
    rect[1] = frame * (uint32_t)arg2;
    rect[2] = width;
    rect[3] = (frame + 1u) * (uint32_t)arg2;

    int plain = scale == 0x100u;
    slot = 0xa;
    source = FIELD(void *, self, 0x3cc);
    CALL_THIS((*(uint32_t **)source)[0], source, &slot);
    CALL_THIS((*(uint32_t **)strip)[2], strip, slot, 0xffffffffu);
    FIELD(uint32_t *, self, 0x3a4)[slot] = 0u;

    uint32_t *target = arg1;
    uint32_t *vt = (uint32_t *)*target;
    uint32_t y = FIELD(int32_t, self, 0x420) + cellH / 2 + (uint32_t)row * 87u - arg2 / 2;
    uint32_t x = FIELD(int32_t, self, 0x41c) + cellW / 2 - width / 2 + (uint32_t)col * 55u;
    image = *(void **)(FIELD(uint8_t *, self, 0x3dc) + slot * 8u + 4u);

    if (plain)
        return CALL_THIS(vt[2], target, image, x, y, rect, 0u, 0u);
    return CALL_THIS(vt[4], target, image, x, y, scale, rect, 0u, 0u);
}
