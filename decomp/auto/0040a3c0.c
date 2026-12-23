#include "../decomp.h"

/* per-frame phase machine: dispatches on the low 7 bits of the global state word and advances one stage */
typedef struct SharedRef {
    uint32_t vtbl; /* 0x00 */
    uint32_t obj;  /* 0x04 */
    uint32_t next; /* 0x08 */
    uint32_t prev; /* 0x0c */
} SharedRef;
_Static_assert(offsetof(SharedRef, vtbl) == 0x00, "SharedRef.vtbl");
_Static_assert(offsetof(SharedRef, obj) == 0x04, "SharedRef.obj");
_Static_assert(offsetof(SharedRef, next) == 0x08, "SharedRef.next");
_Static_assert(offsetof(SharedRef, prev) == 0x0c, "SharedRef.prev");

GAME_FN(0x40a3c0, CDECLCALL, uint32_t, sub_40a3c0_40a3c0, (void)) {
    uint32_t b3 = GAME_VAR(uint8_t, 0xa550a3);
    uint32_t ebx = GAME_VAR(uint32_t, 0xa550a0) & 0xffffu;
    uint32_t var_0c = b3 >> 4;
    uint32_t var_18 = (b3 >> 1) & 1u;
    uint32_t var_14 = b3 & 1u;

    uint32_t var_10 = ((uint32_t)GAME_VAR(uint16_t, 0xa550a6) << 16)
                    | (GAME_VAR(uint32_t, 0xa550a4) & 0xffffu);

    ebx >>= 15;

    uint32_t r = CALL_CDECL(0x402460, var_10 & 0xfffu);
    var_10 = (var_10 & 0xfffff000u) | (r & 0xfffu);
    uint32_t edi = r & 0xfffu;

    uint32_t state = GAME_VAR(uint32_t, 0xa558ac);
    uint32_t sel = state & 0x7fu;

    if (sel > 3) return sel;

    switch (sel) {
    case 0: {
        CALL_CDECL(0x568610, ebx, var_0c, &var_10, var_18, var_14);

        GAME_VAR(uint32_t, 0xa55e00u + 0x90u * var_0c + 0xd44u * (ebx & 1u)) |= 0x20008u;

        uint32_t ptr = CALL_CDECL(0x5700f0, ebx, var_0c, 0);
        uint32_t toff = 0xd44u * (ebx & 1u);
        uint32_t old = GAME_VAR(uint32_t, ptr);
        uint32_t tb = GAME_VAR(uint8_t, 0xa55d66u + toff);
        GAME_VAR(uint32_t, ptr) = (old & 0x80ffffffu) | ((tb & 0x7fu) << 24);
        GAME_VAR(uint16_t, 0xa55d66u + toff) = (uint16_t)(GAME_VAR(uint16_t, 0xa55d66u + toff) + 1u);

        uint32_t al = (((var_14 & 0xffu) << 1) | ((var_18 & 0xffu) & 1u)) & 0xffu;
        uint32_t cx = (al << 8) | (var_0c & 0xffu);
        cx = (cx << 6) | (ebx & 1u);
        var_18 = (var_18 & 0xffff0000u) | (cx & 0xffffu);

        uint32_t obj = CALL_CDECL(0x54a1d0, 0x188);
        uint32_t res;
        if (obj == 0) res = 0;
        else {
            /* the callee keeps the low byte of this pointer, so it has to be the original's slot */
            uint32_t *slot = (uint32_t *)(uintptr_t)(guest_frame() + 0x18);
            *slot = var_18;
            res = CALL_THIS(0x44fcc0, (void *)obj, edi, slot);
        }

        uint32_t g = GAME_VAR(uint32_t, 0x5f3280);

        SharedRef sr;
        sr.vtbl = 0x5da438u;
        sr.obj = 0;
        sr.next = 0;
        sr.prev = 0;

        CALL_THIS(0x544120, &sr, res);

        uint32_t endv = GAME_VAR(uint32_t, g + 0x1330u);
        CALL_THIS(0x40c3e0, (void *)(g + 0x1328u), endv, &sr);

        CALL_THIS(0x40c240, &sr);

        uint32_t g2 = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t vtbl = GAME_VAR(uint32_t, g2 + 0x3cu);
        uint32_t fn = GAME_VAR(uint32_t, vtbl + 0x24u);
        CALL_THIS(fn, (void *)(g2 + 0x3cu), edi);

        uint32_t s = GAME_VAR(uint32_t, 0xa558ac) & 0xffffc07fu;
        s = s ^ (((s + 1u) ^ s) & 0x7fu);
        GAME_VAR(uint32_t, 0xa558ac) = s;
        return s;
    }
    case 1: {
        uint32_t eax = state;
        uint32_t edx = (eax & 0xffffff80u) + 0x80u;
        edx ^= eax;
        edx &= 0x3f80u;
        eax ^= edx;
        GAME_VAR(uint32_t, 0xa558ac) = eax;
        if ((eax & 0x3f80u) >= 0x400u) {
            uint32_t ecx = eax & 0xffffc07fu;
            ecx = ecx ^ (((ecx + 1u) ^ ecx) & 0x7fu);
            GAME_VAR(uint32_t, 0xa558ac) = ecx;
        }
        return eax & 0x3f80u;
    }
    case 2: {
        uint32_t al = (((var_14 & 0xffu) << 1) | ((var_18 & 0xffu) & 1u)) & 0xffu;
        uint32_t cx = (al << 8) | (var_0c & 0xffu);
        cx = (cx << 6) | (ebx & 1u);
        var_0c = (var_0c & 0xffff0000u) | (cx & 0xffffu);

        CALL_CDECL(0x40ce70, edi, &var_0c);

        uint32_t eax = GAME_VAR(uint32_t, 0xa558ac);
        eax = eax ^ (((eax + 1u) ^ eax) & 0x7fu);
        GAME_VAR(uint32_t, 0xa558ac) = eax;
        return eax;
    }
    default: { /* case 3 */
        uint32_t g = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t p = GAME_VAR(uint32_t, g + 0x132cu);
        uint32_t end = GAME_VAR(uint32_t, g + 0x1330u);
        if (p == end) {
            uint32_t ecx = state & 0xffffbfffu;
            GAME_VAR(uint32_t, 0xa558ac) = ecx;
            return end;
        }
        for (;;) {
            uint32_t objp = GAME_VAR(uint32_t, p + 4u);
            uint32_t vtbl = GAME_VAR(uint32_t, objp);
            uint32_t fn = GAME_VAR(uint32_t, vtbl + 4u);
            uint32_t res = CALL_THIS(fn, (void *)objp);
            if ((res & 0xffu) != 0) return res;
            end = GAME_VAR(uint32_t, g + 0x1330u);
            p += 0x10u;
            if (p == end) break;
        }
        uint32_t ecx = GAME_VAR(uint32_t, 0xa558ac) & 0xffffbfffu;
        GAME_VAR(uint32_t, 0xa558ac) = ecx;
        return end;
    }
    }
}
