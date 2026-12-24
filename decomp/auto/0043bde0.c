#include "../decomp.h"

static int32_t a32_add(int32_t a, int32_t b)
{
    return (int32_t)((uint32_t)a + (uint32_t)b);
}

static int32_t a32_sub(int32_t a, int32_t b)
{
    return (int32_t)((uint32_t)a - (uint32_t)b);
}

static int32_t a32_mul(int32_t a, int32_t b)
{
    return (int32_t)((uint32_t)a * (uint32_t)b);
}

static int32_t a32_shl(int32_t x, unsigned n)
{
    return (int32_t)((uint32_t)x << (n & 31u));
}

static int32_t a32_sar(int32_t x, unsigned n)
{
    uint32_t u = (uint32_t)x;
    uint32_t r;
    n &= 31u;
    if (n == 0) return x;
    r = u >> n;
    if (x < 0) r |= ~(uint32_t)0 << (32u - n);
    return (int32_t)r;
}

GAME_FN(0x43bde0, THISCALL, uint32_t, sub_43bde0, (uint8_t *self, uint32_t *ctx))
{
    volatile uint32_t *fp = (volatile uint32_t *)guest_frame();
    uint32_t *obj64;
    int32_t base;
    uint32_t *obj0;

    if (*(uint8_t *)(self + 0x3c) == 0) return 0;

    obj64 = (uint32_t *)(self + 0x64);
    base = a32_add(*(int32_t *)(self + 0x18), *(int32_t *)(self + 0x14));
    fp[5] = (uint32_t)(*(uint32_t *)(self + 0x20) + *(uint32_t *)(self + 0x1c));

    obj0 = (uint32_t *)CALL_THIS(0x417f40, obj64, 0);
    {
        uint32_t *vt0 = (uint32_t *)obj0[0];
        CALL_THIS(vt0[14], obj0, (uint32_t *)(fp + 7), (uint32_t *)(fp + 9));
    }

    {
        uint32_t *obj2 = (uint32_t *)CALL_THIS(0x417f40, obj64, 0);
        int32_t width;
        int32_t coord;
        uint32_t *vtctx;

        fp[6] = (uint32_t)(uintptr_t)obj2;
        width = (int32_t)fp[7];
        coord = a32_sub(*(int32_t *)(self + 0x14), width / 2);
        vtctx = (uint32_t *)ctx[0];
        CALL_THIS(vtctx[19], ctx,
                  obj2,
                  (uint32_t)coord,
                  fp[5],
                  0, 0, 0);
    }

    {
        int32_t f0 = *(int32_t *)(self + 0xf0);

        if (f0 == 1) {
            uint32_t *objA;
            int32_t W;
            int32_t halfW;
            int32_t first;
            int32_t val;
            int32_t tbl;
            int32_t second;
            uint32_t *objB;

            objA = (uint32_t *)CALL_THIS(0x417f40, obj64, 1);
            {
                uint32_t *vtA = (uint32_t *)objA[0];
                CALL_THIS(vtA[14], objA, (uint32_t *)(fp + 11), (uint32_t *)(fp + 10));
            }

            W = a32_sub(*(int32_t *)(self + 0x4c), *(int32_t *)(self + 0x48));
            fp[8] = (uint32_t)W;
            halfW = W / 2;
            fp[6] = (uint32_t)halfW;

            if (*(int32_t *)(self + 0x2c) == 3) {
                first = *(int32_t *)(self + 0x30);
            } else {
                int32_t span = a32_sub(*(int32_t *)(self + 0x5c), *(int32_t *)(self + 0x58));
                int32_t d;
                int32_t prod;

                fp[4] = (uint32_t)span;
                d = a32_sub(*(int32_t *)(self + 0x54), *(int32_t *)(self + 0x58));
                prod = a32_mul(d, W);
                fp[7] = (uint32_t)prod;
                first = a32_add(span / 2, prod) / span;
            }

            val = a32_sub(first, halfW);
            fp[7] = (uint32_t)val;

            {
                int32_t q = a32_shl(val, 7) / halfW;
                uint32_t idx = (uint32_t)q & 0x1ffu;
                int32_t tv = ((int32_t *)0xa52ee8)[idx];
                tbl = a32_sar(a32_shl(tv, 3), 16);
                fp[9] = (uint32_t)tbl;
            }

            if (*(int32_t *)(self + 0x2c) == 3) {
                second = *(int32_t *)(self + 0x30);
            } else {
                int32_t c58 = *(int32_t *)(self + 0x58);
                int32_t d2 = a32_sub(*(int32_t *)(self + 0x54), c58);
                int32_t span2 = a32_sub(*(int32_t *)(self + 0x5c), c58);
                int32_t prod2 = a32_mul(d2, W);

                fp[4] = (uint32_t)span2;
                second = a32_add(span2 / 2, prod2) / span2;
            }

            fp[6] = (uint32_t)second;
            objB = (uint32_t *)CALL_THIS(0x417f40, obj64, 1);

            {
                int32_t angle = val / 7;
                int32_t sum1 = (int32_t)fp[5];
                int32_t y = a32_add(a32_add(tbl, sum1), 0x3d);
                int32_t x = a32_add(
                    a32_add(
                        a32_add(*(int32_t *)(self + 0x48) / 2, second),
                        base),
                    *(int32_t *)(self + 0x44));

                CALL_CDECL(0x422840, ctx, objB,
                           (uint32_t)x, (uint32_t)y, (uint32_t)angle,
                           0x10000, 0x10000, 0);
            }
        } else {
            int32_t valC;
            int32_t interp;
            uint32_t pRectVal;
            uint32_t *p6c;

            fp[15] = 600;
            fp[12] = 0;
            fp[13] = 0;
            fp[14] = (uint32_t)a32_add(
                a32_add(*(int32_t *)(self + 0x4c), base),
                *(int32_t *)(self + 0x44));

            fp[9] = (f0 == 6) ? 0u : (uint32_t)(uintptr_t)(fp + 12);

            p6c = *(uint32_t **)(self + 0x6c);
            valC = (int32_t)p6c[3];
            fp[7] = (uint32_t)valC;

            if (*(int32_t *)(self + 0x2c) == 3) {
                interp = *(int32_t *)(self + 0x30);
            } else {
                int32_t Wb = a32_sub(*(int32_t *)(self + 0x4c), *(int32_t *)(self + 0x48));
                int32_t span = a32_sub(*(int32_t *)(self + 0x5c), *(int32_t *)(self + 0x58));
                int32_t d = a32_sub(*(int32_t *)(self + 0x54), *(int32_t *)(self + 0x58));
                int32_t prod = a32_mul(Wb, d);

                fp[4] = (uint32_t)span;
                interp = a32_add(span / 2, prod) / span;
            }

            fp[6] = (uint32_t)interp;
            fp[4] = 1;

            {
                uint32_t *objb4 = *(uint32_t **)(self + 0xb4);
                uint32_t *vtb4 = (uint32_t *)objb4[0];
                CALL_THIS(vtb4[0], objb4, (uint32_t *)(fp + 4));
            }

            {
                uint32_t idx;
                uint32_t *vt64 = (uint32_t *)obj64[0];
                CALL_THIS(vt64[2], obj64, fp[4], 0xffffffff);
                idx = fp[4];
                {
                    uint32_t *arr = *(uint32_t **)(self + 0x8c);
                    arr[idx] = 0;
                }

                pRectVal = fp[9];
                valC = (int32_t)fp[7];
                {
                    int32_t rem = valC % 1000;
                    int32_t quot = valC / 1000;
                    int32_t sum1 = (int32_t)fp[5];
                    int32_t arg3 = a32_sub(sum1, rem);
                    int32_t arg2 = a32_add(
                        a32_add(a32_sub((int32_t)fp[6], quot), base),
                        *(int32_t *)(self + 0x44));
                    uint32_t vtctx = ctx[0];
                    uint32_t *tblc4 = *(uint32_t **)(self + 0xc4);
                    uint32_t entry = tblc4[idx * 2 + 1];

                    fp[9] = vtctx;
                    CALL_THIS(((uint32_t *)vtctx)[19], ctx,
                              entry, (uint32_t)arg2, (uint32_t)arg3,
                              0, 0, pRectVal);
                }
            }
        }
    }

    {
        int32_t idx = ((*(int32_t *)(self + 0x28) == -1) +
                       (*(int32_t *)(self + 0x24) == -1)) * 2 + 2;
        uint32_t *p6c = *(uint32_t **)(self + 0x6c);
        uint32_t resource = p6c[idx * 2 + 1];

        fp[4] = (uint32_t)idx;
        fp[7] = resource;

        {
            uint32_t *objb4 = *(uint32_t **)(self + 0xb4);
            uint32_t *vtb4 = (uint32_t *)objb4[0];
            CALL_THIS(vtb4[0], objb4, (uint32_t *)(fp + 4));
        }

        {
            uint32_t *vt64 = (uint32_t *)obj64[0];
            CALL_THIS(vt64[2], obj64, fp[4], 0xffffffff);
        }

        {
            uint32_t idxm = fp[4];
            uint32_t *arr = *(uint32_t **)(self + 0x8c);
            int32_t r = (int32_t)fp[7];
            int32_t rem = r % 1000;
            int32_t quot = r / 1000;
            int32_t sum1 = (int32_t)fp[5];
            int32_t arg3 = a32_sub(sum1, rem);
            int32_t arg2 = a32_sub(base, quot);
            uint32_t vtctx = ctx[0];
            uint32_t *tblc4 = *(uint32_t **)(self + 0xc4);
            uint32_t entry;

            arr[idxm] = 0;
            entry = tblc4[idxm * 2 + 1];
            CALL_THIS(((uint32_t *)vtctx)[19], ctx,
                      entry, (uint32_t)arg2, (uint32_t)arg3,
                      0, 0, 0);
        }
    }

    {
        int32_t idx = ((*(int32_t *)(self + 0x28) == 1) +
                       (*(int32_t *)(self + 0x24) == 1)) * 2 + 3;
        uint32_t *p6c = *(uint32_t **)(self + 0x6c);
        uint32_t resource = p6c[idx * 2 + 1];

        fp[4] = (uint32_t)idx;
        fp[9] = resource;

        {
            uint32_t *objb4 = *(uint32_t **)(self + 0xb4);
            uint32_t *vtb4 = (uint32_t *)objb4[0];
            CALL_THIS(vtb4[0], objb4, (uint32_t *)(fp + 4));
        }

        {
            uint32_t *vt64 = (uint32_t *)obj64[0];
            CALL_THIS(vt64[2], obj64, fp[4], 0xffffffff);
        }

        {
            uint32_t idxm = fp[4];
            uint32_t *arr = *(uint32_t **)(self + 0x8c);
            int32_t r = (int32_t)resource;
            int32_t rem = r % 1000;
            int32_t quot = r / 1000;
            int32_t sum1 = (int32_t)fp[5];
            int32_t arg3 = a32_sub(sum1, rem);
            int32_t arg2;
            uint32_t vtctx = ctx[0];
            uint32_t *tblc4;
            uint32_t entry;

            arr[idxm] = 0;
            arg2 = a32_add(
                a32_add(a32_sub(base, quot), *(int32_t *)(self + 0x4c)),
                *(int32_t *)(self + 0x44));

            fp[9] = vtctx;
            tblc4 = *(uint32_t **)(self + 0xc4);
            entry = tblc4[idxm * 2 + 1];
            CALL_THIS(((uint32_t *)vtctx)[19], ctx,
                      entry, (uint32_t)arg2, (uint32_t)arg3,
                      0, 0, 0);
        }
    }

    return 0;
}
