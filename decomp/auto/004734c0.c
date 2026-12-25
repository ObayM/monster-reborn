#include "../decomp.h"

/* constructs a UI object: initialises sub-objects, formats/sets a caption, and positions it centred on a3/a4 */
GAME_FN(0x4734c0, THISCALL, uint32_t, UiObject_Init, (uint8_t *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)) {
    uint32_t byval[4];
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t arg1, arg2, src, p1, p2;
    uint32_t c0, c1, c2, c3;
    uint8_t *obj, *o2, *o3;
    uint32_t xv, x, x2, x3;
    uint32_t o2_addr, arr_addr, base_addr, o3_addr;
    uint32_t *vt, *vto2, *vtobj, *vto3;
    int32_t w, h;
    uint32_t coord_x, coord_y, mode;

    *(uint32_t *)(frame + 0x14) = (uint32_t)(uintptr_t)self;

    CALL(sub_461480, self);
    CALL(Array_ForEachStride, (uint32_t)(uintptr_t)(self + 0xf0), 0xc8, 2, 0x447960, 0x448080);

    arg1 = *(uint32_t *)(frame + 0x4c);
    arg2 = *(uint32_t *)(frame + 0x50);
    *(uint32_t *)(self + 0x284) = arg1;
    *(uint32_t *)(self + 0x000) = STR(0x5db8f0, "p6G");
    *(uint32_t *)(self + 0x09c) = arg2;

    src = *(uint32_t *)(uintptr_t)(0x5f334c + (arg1 << 4));
    if (src == 0) {
        src = ADDR(String_Empty);
    }

    p1 = CALL(String_Construct, frame + 0x2c, (const char *)(uintptr_t)src, frame + 0x4c);
    p2 = CALL(String_Construct, frame + 0x1c, (const char *)(uintptr_t)STR(0x5eb5e0, "Mege/y/"), frame + 0x50);

    *(uint32_t *)(frame + 0x18) = (uint32_t)(uintptr_t)((uint8_t *)byval);
    CALL(StrCopyAppend_40eed0, (uint8_t *)byval, p2, p1);

    c0 = *(uint32_t *)((uint8_t *)byval);
    c1 = *(uint32_t *)(((uint8_t *)byval + 4));
    c2 = *(uint32_t *)(((uint8_t *)byval + 8));
    c3 = *(uint32_t *)(((uint8_t *)byval + 12));

    obj = self + 0x10;
    vt = *(uint32_t **)obj;
    CALL_THIS(vt[0], obj, c0, c1, c2, c3);

    CALL(RefString_Release, frame + 0x1c, 1);
    CALL(RefString_Release, frame + 0x2c, 1);

    xv = *(uint32_t *)(self + 0xbc);
    *(uint32_t *)(self + 0x0c) = 0xbbb;
    o2_addr = *(uint32_t *)(obj + 0x50);
    o2 = (uint8_t *)(uintptr_t)o2_addr;
    *(uint32_t *)(frame + 0x4c) = xv;

    vto2 = *(uint32_t **)o2;
    CALL_THIS(vto2[0], o2, frame + 0x4c);

    x = *(uint32_t *)(frame + 0x4c);
    vtobj = *(uint32_t **)obj;
    CALL_THIS(vtobj[2], obj, x, 0xffffffffu);

    arr_addr = *(uint32_t *)(obj + 0x28);
    x2 = *(uint32_t *)(frame + 0x4c);
    *(uint32_t *)(uintptr_t)(arr_addr + (x2 << 2)) = 0;

    base_addr = *(uint32_t *)(obj + 0x60);
    x3 = *(uint32_t *)(frame + 0x4c);
    o3_addr = *(uint32_t *)(uintptr_t)(base_addr + x3 * 8 + 4);
    o3 = (uint8_t *)(uintptr_t)o3_addr;

    vto3 = *(uint32_t **)o3;
    CALL_THIS(vto3[14], o3, frame + 0x0c, frame + 0x10);

    w = *(int32_t *)(frame + 0x0c);
    coord_x = *(uint32_t *)(frame + 0x54) - (uint32_t)(w / 2);
    h = *(int32_t *)(frame + 0x10);
    coord_y = *(uint32_t *)(frame + 0x58) - (uint32_t)(h / 2);

    mode = *(uint32_t *)(self + 0x284);
    *(uint32_t *)(self + 0xa0) = coord_x;
    *(uint32_t *)(self + 0xa4) = coord_y;
    CALL(sub_473800, self, (int32_t)mode);

    *(uint32_t *)(self + 0x280) = 0xffffffffu;
    *(uint32_t *)(self + 0xc0) = 0;
    *(uint32_t *)(self + 0xc4) = 1;

    return (uint32_t)(uintptr_t)self;
}
