#include "../decomp.h"

#define U32(a) (*(uint32_t *)(uint32_t)(a))
#define VTS(o, off) U32(U32(o) + (off))

/* draws the 3 pieces of a bordered panel/window frame onto surface p, then an extra strip if self+0x14 is set */
GAME_FN(0x41bb40, THISCALL, uint32_t, sub_41bb40, (uint32_t self, uint32_t p)) {
    uint32_t s[8];
    uint32_t tmp;
    uint32_t ret;
    uint32_t sub, obj2, o3, o5, o4, obj_a, o;
    uint32_t n, r, eax2, h, q;
    uint32_t w;

    CALL_THIS(VTS(U32(self + 0x1dc), 0x14), U32(self + 0x1dc), p);
    w = *(uint16_t *)(self + 0x14);
    if (CALL_CDECL(0x402690, w) != 0) {
        sub = self + 0xdc;
        CALL_THIS(VTS(sub, 0x38), sub, (uint32_t)&s[1], (uint32_t)&s[3]);
        CALL_THIS(VTS(self, 0x20), self, p, U32(self + 0x1c8) - U32(self + 0x1b8) - 1);
        r = (uint16_t)CALL_CDECL(0x5be130);
        eax2 = (uint32_t)(r == 0) - U32(self + 0x1b8) + U32(self + 0x1c8);
        CALL_THIS(VTS(p, 8), p, sub, U32(self + 0x1c4) - s[1], eax2, 0, 0, 0);

        w = *(uint16_t *)(self + 0x14);
        n = CALL_CDECL(0x402650, w) & 0xffff;
        obj2 = self + 0x1c;
        tmp = 0;
        CALL_THIS(VTS(U32(self + 0x6c), 0), U32(self + 0x6c), (uint32_t)&tmp);
        CALL_THIS(VTS(obj2, 8), obj2, tmp, 0xffffffff);
        U32(U32(obj2 + 0x28) + tmp * 4) = 0;
        o3 = U32(U32(obj2 + 0x60) + tmp * 8 + 4);
        CALL_THIS(VTS(o3, 0x38), o3, (uint32_t)&s[0], (uint32_t)&s[2]);
        q = (uint32_t)((int32_t)s[0] / *(int32_t *)(U32(self + 0x24) + 4));
        s[5] = 0;
        s[4] = (n - 1) * q;
        s[0] = q;
        s[6] = n * q;
        s[7] = s[2];
        tmp = 0;
        o5 = U32(obj2 + 0x50);
        CALL_THIS(VTS(o5, 0), o5, (uint32_t)&tmp);
        CALL_THIS(VTS(obj2, 8), obj2, tmp, 0xffffffff);
        U32(U32(obj2 + 0x28) + tmp * 4) = 0;
        o3 = U32(U32(obj2 + 0x60) + tmp * 8 + 4);
        CALL_THIS(VTS(p, 0x4c), p, o3, U32(self + 0x1bc) - 1,
                  U32(self + 0x1c8) - U32(self + 0x1b8), (uint32_t)&s[4], 0, 0);

        w = *(uint16_t *)(self + 0x14);
        n = CALL_CDECL(0x4025d0, w) & 0xffff;
        tmp = 1;
        o5 = U32(obj2 + 0x50);
        CALL_THIS(VTS(o5, 0), o5, (uint32_t)&tmp);
        CALL_THIS(VTS(obj2, 8), obj2, tmp, 0xffffffff);
        U32(U32(obj2 + 0x28) + tmp * 4) = 0;
        o3 = U32(U32(obj2 + 0x60) + tmp * 8 + 4);
        CALL_THIS(VTS(o3, 0x38), o3, (uint32_t)&s[0], (uint32_t)&s[2]);
        q = (uint32_t)((int32_t)s[0] / *(int32_t *)(U32(self + 0x24) + 0xc));
        s[5] = 0;
        s[4] = (n - 1) * q;
        s[0] = q;
        s[6] = n * q;
        s[7] = s[2];
        tmp = 1;
        o5 = U32(obj2 + 0x50);
        CALL_THIS(VTS(o5, 0), o5, (uint32_t)&tmp);
        CALL_THIS(VTS(obj2, 8), obj2, tmp, 0xffffffff);
        U32(U32(obj2 + 0x28) + tmp * 4) = 0;
        o3 = U32(U32(obj2 + 0x60) + tmp * 8 + 4);
        CALL_THIS(VTS(p, 0x4c), p, o3, U32(self + 0x1bc) + 0xf,
                  U32(self + 0x1c8) - U32(self + 0x1b8), (uint32_t)&s[4], 0, 0);
    }

    ret = U32(self + 0x14);
    if (ret != 0) {
        obj_a = self + 0xc8;
        o4 = CALL_THIS(VTS(obj_a, 8), obj_a);
        CALL_THIS(VTS(o4, 0x38), o4, (uint32_t)&s[3], (uint32_t)&tmp);
        w = *(uint16_t *)(self + 0x14);
        h = U32(self + 0x1c8) - U32(self + 0x1c0);
        if (CALL_CDECL(0x402690, w) != 0) {
            h += 0xffffffffu - U32(self + 0x1b8);
        }
        s[5] = U32(self + 0x1c0);
        s[4] = 0;
        s[6] = 0x320;
        s[7] = U32(self + 0x1c0) + h;
        o5 = U32(self + 0x1dc);
        r = CALL_THIS(VTS(o5, 0x2c), o5);
        o = CALL_THIS(VTS(obj_a, 8), obj_a);
        ret = CALL_THIS(VTS(p, 0x4c), p, o, U32(self + 0x1bc), U32(self + 0x1c0) - r,
                        0, 0, (uint32_t)&s[4]);
    }
    return ret;
}
