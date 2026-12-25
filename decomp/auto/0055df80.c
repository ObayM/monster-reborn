#include "../decomp.h"

/* Builds a temporary string object from src and passes it by value to the owner's virtual method. */
static uint32_t Obj_Read_55df80(const uint32_t *obj, uint32_t off) {
    return *(const volatile uint32_t *)((const uint8_t *)obj + off);
}

static void Obj_Write_55df80(uint32_t *obj, uint32_t off, uint32_t val) {
    *(volatile uint32_t *)((uint8_t *)obj + off) = val;
}

GAME_FN(0x55df80, THISCALL, uint32_t, sub_55df80, (uint32_t *self, uint8_t *src)) {
    uint32_t obj[4];
    uint8_t *volatile src_slot = src;
    uint32_t *volatile self_slot = self;
    uint8_t *p;
    uint8_t *ptr;
    uint8_t *dst;
    uint8_t *s;
    uint32_t rcx;
    uint32_t len;
    uint32_t cap;
    uint32_t dw;
    uint32_t rem;
    uint32_t i;
    uint32_t off;
    uint32_t v;
    uint32_t vtbl;
    uint32_t *vtable;
    uint32_t *thisp;
    uint8_t al;

    obj[0] = 0;
    obj[1] = 0;
    obj[2] = 0;
    obj[3] = 0;
    Obj_Write_55df80(obj, 0, 0);
    Obj_Write_55df80(obj, 4, 0);
    Obj_Write_55df80(obj, 8, 0);
    Obj_Write_55df80(obj, 12, 0);
    *((volatile uint8_t *)obj + 0) = (uint8_t)(uint32_t)src_slot;

    rcx = 0xffffffffu;
    p = (uint8_t *)src_slot;
    for (;;) {
        if (rcx == 0) break;
        rcx--;
        al = *p++;
        if (al == 0) break;
    }
    len = (~rcx) - 1u;

    if (len > 0xfffffffdU) {
        CALL(Xlen_5c1ad6);
    }

    ptr = (uint8_t *)Obj_Read_55df80(obj, 4);
    if (ptr != 0) {
        al = *(ptr - 1);
        if (al != 0 && al != 0xff) {
            if (len != 0) goto L_alloc_copy;
            al = (uint8_t)(al - 1);
            *(ptr - 1) = al;
            CALL(RefString_Release, obj, 0u);
            goto L_notify;
        }
    }

    if (len == 0) {
        CALL(RefString_Release, obj, 1u);
        goto L_notify;
    }

    cap = Obj_Read_55df80(obj, 12);
    if (cap > 0x1fu || cap < len) {
        CALL(RefString_Release, obj, 1u);
        goto L_alloc_copy;
    }
    goto L_copy;

L_alloc_copy:
    CALL(String_Copy, obj, len);

L_copy:
    dst = (uint8_t *)Obj_Read_55df80(obj, 4);
    s = (uint8_t *)src_slot;
    dw = len >> 2;
    for (i = 0; i < dw; i++) {
        off = i << 2;
        v = (uint32_t)s[off]
          | ((uint32_t)s[off + 1] << 8)
          | ((uint32_t)s[off + 2] << 16)
          | ((uint32_t)s[off + 3] << 24);
        dst[off] = (uint8_t)v;
        dst[off + 1] = (uint8_t)(v >> 8);
        dst[off + 2] = (uint8_t)(v >> 16);
        dst[off + 3] = (uint8_t)(v >> 24);
    }
    rem = len & 3u;
    for (i = 0; i < rem; i++) {
        dst[(len & ~3u) + i] = s[(len & ~3u) + i];
    }
    Obj_Write_55df80(obj, 8, len);
    dst[len] = 0;

L_notify:
    thisp = (uint32_t *)self_slot;
    vtbl = *(volatile uint32_t *)thisp;
    vtable = (uint32_t *)vtbl;
    return CALL_THIS(vtable[0x11], thisp,
        Obj_Read_55df80(obj, 0),
        Obj_Read_55df80(obj, 4),
        Obj_Read_55df80(obj, 8),
        Obj_Read_55df80(obj, 12));
}
