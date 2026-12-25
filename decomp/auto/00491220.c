#include "../decomp.h"

static uint32_t s491220_rd32(uint32_t a) { return *(volatile uint32_t *)(uintptr_t)a; }
static void s491220_wr32(uint32_t a, uint32_t v) { *(volatile uint32_t *)(uintptr_t)a = v; }
static uint8_t s491220_rd8(uint32_t a) { return *(volatile uint8_t *)(uintptr_t)a; }

static void s491220_copy(uint32_t dst, uint32_t src, uint32_t n)
{
    uint32_t d = n >> 2;
    while (d != 0) {
        uint32_t v;
        d--;
        v = s491220_rd32(src);
        s491220_wr32(dst, v);
        src += 4;
        dst += 4;
    }
    uint32_t b = n & 3;
    while (b != 0) {
        b--;
        *(volatile uint8_t *)(uintptr_t)dst = *(volatile uint8_t *)(uintptr_t)src;
        src++;
        dst++;
    }
}

/* reads/decompresses bytes from an ACM stream into a caller buffer */
GAME_FN(0x491220, THISCALL, uint32_t, Stream_Read_491220, (uint8_t *self, uint8_t *dest, uint32_t size)) {
    uint32_t thisp = (uint32_t)(uintptr_t)self;
    uint32_t destp = (uint32_t)(uintptr_t)dest;
    uint32_t remaining = size;
    volatile uint32_t local[2];
    uint32_t take;
    uint32_t avail;

    if (destp == 0)
        return 0;

    avail = s491220_rd32(thisp - 0x1c);
    take = avail;
    if (take >= remaining)
        take = remaining;

    if (take != 0) {
        uint32_t src = s491220_rd32(thisp - 0x20) + s491220_rd32(thisp - 0x18);
        s491220_copy(destp, src, take);

        uint32_t old_avail = s491220_rd32(thisp - 0x1c);
        uint32_t old_off = s491220_rd32(thisp - 0x18);
        destp += take;
        remaining -= take;
        uint32_t new_avail = old_avail - take;
        uint32_t new_off = old_off + take;
        s491220_wr32(thisp - 0x1c, new_avail);
        s491220_wr32(thisp - 0x18, new_off);
        if (new_avail == 0)
            s491220_wr32(thisp - 0x18, 0);
    }

    if (remaining == 0)
        return take;

    {
        uint32_t branch_field = s491220_rd32(thisp - 0x14);
        uint32_t local_addr = (uint32_t)(uintptr_t)&local[0];

        if (branch_field > remaining) {
            uint32_t handle = s491220_rd32(thisp - 0x24);
            if (CALL_STD(0x5cff00, handle, branch_field, local_addr, 1) != 0)
                return 0;

            {
                uint32_t buf1 = s491220_rd32(thisp - 0x20);
                uint32_t desired1 = s491220_rd32(thisp - 0x14);
                uint32_t res1;

                if (buf1 == 0) {
                    res1 = CALL_STD(GAME_VAR(uint32_t, 0x5da1a4), 0, desired1);
                } else {
                    uint32_t gs = CALL_STD(GAME_VAR(uint32_t, 0x5da1a8), s491220_rd32(thisp - 0x10));
                    if (gs < desired1)
                        res1 = CALL_STD(GAME_VAR(uint32_t, 0x5da1ac), buf1, desired1, 2);
                    else
                        res1 = buf1;
                }
                if (res1 == 0)
                    (void)CALL_STD(GAME_VAR(uint32_t, 0x5da1b0));

                uint32_t desired2 = local[0];
                s491220_wr32(thisp - 0x20, res1);

                uint32_t buf2 = s491220_rd32(thisp - 0x10);
                uint32_t res2;
                if (buf2 == 0) {
                    res2 = CALL_STD(GAME_VAR(uint32_t, 0x5da1a4), 0, desired2);
                } else {
                    uint32_t gs = CALL_STD(GAME_VAR(uint32_t, 0x5da1a8), buf2);
                    if (gs < desired2)
                        res2 = CALL_STD(GAME_VAR(uint32_t, 0x5da1ac), buf2, desired2, 2);
                    else
                        res2 = buf2;
                }
                if (res2 == 0)
                    (void)CALL_STD(GAME_VAR(uint32_t, 0x5da1b0));
                s491220_wr32(thisp - 0x10, res2);

                uint32_t stream = s491220_rd32(thisp - 0xc);
                uint32_t vt = s491220_rd32(stream);
                uint32_t vret = CALL_THIS(s491220_rd32(vt + 0xc), (void *)(uintptr_t)stream, res2, desired2);

                if (vret != local[0]) {
                    if (s491220_rd8(thisp - 0x8) != 0) {
                        uint32_t stream2 = s491220_rd32(thisp - 0xc);
                        uint32_t vt2 = s491220_rd32(stream2);
                        (void)CALL_THIS(s491220_rd32(vt2 + 0x10), (void *)(uintptr_t)stream2);
                    }
                }

                {
                    uint32_t arg4 = s491220_rd32(thisp - 0x14);
                    uint32_t arg3 = s491220_rd32(thisp - 0x20);
                    uint32_t arg1 = s491220_rd32(thisp - 0x10);
                    uint32_t out = CALL(AcmStream_Convert, (void *)(uintptr_t)(thisp - 0x40),
                                            arg1, vret, arg3, arg4);
                    s491220_wr32(thisp - 0x1c, out);
                    s491220_wr32(thisp - 0x18, 0);

                    uint32_t take2 = out;
                    if (take2 >= remaining)
                        take2 = remaining;
                    if (take2 == 0)
                        return 0;

                    uint32_t src2 = s491220_rd32(thisp - 0x20) + s491220_rd32(thisp - 0x18);
                    s491220_copy(destp, src2, take2);

                    uint32_t old_avail = s491220_rd32(thisp - 0x1c);
                    uint32_t old_off = s491220_rd32(thisp - 0x18);
                    uint32_t new_avail = old_avail - take2;
                    uint32_t new_off = old_off + take2;
                    s491220_wr32(thisp - 0x1c, new_avail);
                    s491220_wr32(thisp - 0x18, new_off);
                    if (new_avail == 0)
                        s491220_wr32(thisp - 0x18, 0);
                    return take2;
                }
            }
        } else {
            uint32_t handle = s491220_rd32(thisp - 0x24);
            if (CALL_STD(0x5cff00, handle, remaining, local_addr, 1) != 0)
                return 0;

            {
                uint32_t buf2 = s491220_rd32(thisp - 0x10);
                uint32_t desired = local[0];
                uint32_t res2;

                if (buf2 == 0) {
                    res2 = CALL_STD(GAME_VAR(uint32_t, 0x5da1a4), 0, desired);
                } else {
                    uint32_t gs = CALL_STD(GAME_VAR(uint32_t, 0x5da1a8), buf2);
                    if (gs < desired)
                        res2 = CALL_STD(GAME_VAR(uint32_t, 0x5da1ac), buf2, desired, 2);
                    else
                        res2 = buf2;
                }
                if (res2 == 0)
                    (void)CALL_STD(GAME_VAR(uint32_t, 0x5da1b0));
                s491220_wr32(thisp - 0x10, res2);

                uint32_t stream = s491220_rd32(thisp - 0xc);
                uint32_t vt = s491220_rd32(stream);
                uint32_t vret = CALL_THIS(s491220_rd32(vt + 0xc), (void *)(uintptr_t)stream, res2, local[0]);

                {
                    uint32_t rem2 = remaining;
                    uint32_t dest2 = destp;
                    uint32_t buf2b = s491220_rd32(thisp - 0x10);
                    local[1] = vret;

                    uint32_t res = CALL(AcmStream_Convert, (void *)(uintptr_t)(thisp - 0x40),
                                             buf2b, vret, dest2, rem2);

                    if (local[1] != local[0] && s491220_rd8(thisp - 0x8) != 0) {
                        uint32_t stream2 = s491220_rd32(thisp - 0xc);
                        uint32_t vt2 = s491220_rd32(stream2);
                        (void)CALL_THIS(s491220_rd32(vt2 + 0x10), (void *)(uintptr_t)stream2);

                        uint32_t obj = s491220_rd32(thisp - 0x40);
                        uint32_t ecx2 = s491220_rd32(obj + 4);
                        uint32_t this2 = ecx2 + (thisp - 0x40);
                        uint32_t vt3 = s491220_rd32(this2);
                        uint32_t sec = CALL_THIS(s491220_rd32(vt3 + 0xc),
                                                 (void *)(uintptr_t)this2,
                                                 dest2 + res, rem2 - res);
                        return res + sec;
                    }
                    return res;
                }
            }
        }
    }
}
