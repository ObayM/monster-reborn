#include "../types/screen.h"

/* hit-test of the mouse position against 8 option rectangles; returns 0 if state is -1, 1 if it is 1, hit index+2, or -1 */
GAME_FN(0x488bc0, THISCALL, int32_t, TitleScreen_HitTestOptions, (TitleScreen *self)) {
    int32_t x, y;
    uint8_t *mouse = GAME_VAR(uint8_t *, ADDR(Pointer_Object));

    if (FIELD(uint8_t, mouse, 0x40) != 0) {
        x = FIELD(int32_t, mouse, 0x4c) + FIELD(int32_t, mouse, 0x44);
        y = FIELD(int32_t, mouse, 0x50) + FIELD(int32_t, mouse, 0x48);
    } else {
        uint8_t *object = (uint8_t *)self->screen.game + 0x248;
        uint32_t *vtbl = *(uint32_t **)object;
        CALL_THIS(vtbl[1], object, &x, &y);
    }

    if (self->volume.pointed_part == -1) return 0;
    if (self->volume.pointed_part == 1) return 1;

    for (int32_t i = 0; i < 8; i++) {
        int32_t index = i + 1;
        int32_t packed = FIELD(int32_t, self->options.list.names, index * 8 + 4);
        int32_t left = packed / 1000;
        int32_t top = packed % 1000;
        int32_t width, height;

        uint8_t *object = self->options.list.ref.obj;
        uint32_t *vtbl = *(uint32_t **)object;
        CALL_THIS(vtbl[0], object, &index);

        uint32_t *layout_vtbl = (uint32_t *)self->options.list.vtbl;
        CALL_THIS(layout_vtbl[2], &self->options, index, 0xffffffff);

        FIELD(int32_t, FIELD(uint8_t *, self, 0xd8), index * 4) = 0;

        OwnedPtr *images = (OwnedPtr *)self->options.list.images.first;
        VCALL(images[index].ptr, SURFACE_GET_SIZE, &width, &height);

        if (i == 5 && CALL(Trunk_HasOlderCards) == 0) continue;
        if (x >= left && x < left + width && y >= top && y < top + height) return i + 2;
    }
    return -1;
}
