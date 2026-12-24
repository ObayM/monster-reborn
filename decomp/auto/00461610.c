#include "../decomp.h"

/* Scans a list of 16-byte entries for an object whose flag at +0xbc is set and centers the view
   on that object's neighbour (or the first object); if none is set, clears the first object's
   active index slot and centers on the first object. */
static uint32_t sub461610_ld32(uint32_t a) { return *(uint32_t *)a; }
static void sub461610_st32(uint32_t a, uint32_t v) { *(uint32_t *)a = v; }
static uint8_t sub461610_ld8(uint32_t a) { return *(uint8_t *)a; }

GAME_FN(0x461610, THISCALL, void, sub_461610_461610, (uint32_t self))
{
    uint32_t begin = sub461610_ld32(self + 0xe0);
    if (begin == 0)
        return;
    if (((sub461610_ld32(self + 0xe4) - begin) & 0xfffffff0u) == 0)
        return;
    uint32_t end = sub461610_ld32(self + 0xe4);
    uint32_t e = begin;

    while (e != end) {
        uint32_t obj = sub461610_ld32(sub461610_ld32(e + 4));
        if (sub461610_ld8(obj + 0xbc) != 0) {
            uint32_t next = e + 0x10;
            if (next == end) {
                uint32_t first = sub461610_ld32(sub461610_ld32(begin + 4));
                uint32_t l4, l0;
                uint32_t r = CALL_THIS(0x417f40, first + 0x10, 0);
                uint32_t vt = sub461610_ld32(r);
                CALL_THIS(sub461610_ld32(vt + 0x38), r, (uint32_t)&l4, (uint32_t)&l0);
                uint32_t x = sub461610_ld32(first + 0xac) + (uint32_t)((int32_t)l4 / 2);
                uint32_t y = sub461610_ld32(first + 0xb4) + (uint32_t)((int32_t)l0 / 2);
                CALL_THIS(0x47fcb0, GAME_VAR(uint32_t, 0x5f33e4), x, y);
                return;
            } else {
                uint32_t nobj = sub461610_ld32(sub461610_ld32(next + 4));
                uint32_t l0, l4;
                uint32_t r = CALL_THIS(0x417f40, nobj + 0x10, 0);
                uint32_t vt = sub461610_ld32(r);
                CALL_THIS(sub461610_ld32(vt + 0x38), r, (uint32_t)&l0, (uint32_t)&l4);
                uint32_t x = sub461610_ld32(nobj + 0xac) + (uint32_t)((int32_t)l0 / 2);
                uint32_t y = sub461610_ld32(nobj + 0xb4) + (uint32_t)((int32_t)l4 / 2);
                CALL_THIS(0x47fcb0, GAME_VAR(uint32_t, 0x5f33e4), x, y);
                return;
            }
        }
        e += 0x10;
    }

    {
        uint32_t first = sub461610_ld32(sub461610_ld32(begin + 4));
        uint32_t comp = first + 0x10;
        uint32_t l0 = 0, l4, l8;
        uint32_t holder = sub461610_ld32(first + 0x60);
        CALL_THIS(sub461610_ld32(sub461610_ld32(holder)), holder, (uint32_t)&l0);
        uint32_t idx = l0;
        uint32_t cvt = sub461610_ld32(comp);
        CALL_THIS(sub461610_ld32(cvt + 0x8), comp, idx, 0xffffffffu);
        uint32_t arr = sub461610_ld32(comp + 0x28);
        sub461610_st32(arr + idx * 4, 0);
        uint32_t arr2 = sub461610_ld32(comp + 0x60);
        uint32_t elem = sub461610_ld32(arr2 + idx * 8 + 4);
        uint32_t evt = sub461610_ld32(elem);
        CALL_THIS(sub461610_ld32(evt + 0x38), elem, (uint32_t)&l4, (uint32_t)&l8);
        uint32_t x = sub461610_ld32(first + 0xac) + (uint32_t)((int32_t)l4 / 2);
        uint32_t y = sub461610_ld32(first + 0xb4) + (uint32_t)((int32_t)l8 / 2);
        CALL_THIS(0x47fcb0, GAME_VAR(uint32_t, 0x5f33e4), x, y);
    }
}
