#include "../decomp.h"

/* Toggles the active ping-pong slot, then (while the stream is active) reads a
   0x50-byte record from the bound stream into a local buffer, storing boundary
   flags and the high bit of each following byte into the active slot. */
typedef struct Sub_548950 Sub_548950;
struct Sub_548950 {
    uint8_t pad00[4];               /* 0x000 */
    int32_t cur;                    /* 0x004 */
    uint8_t pad08[0x20c - 0x008];   /* 0x008 */
    uint8_t flag20c;                /* 0x20c */
    uint8_t pad20d[0x214 - 0x20d];  /* 0x20d */
    int32_t count214;               /* 0x214 */
    int32_t lim218;                 /* 0x218 */
    int32_t lim21c;                 /* 0x21c */
    int32_t lim220;                 /* 0x220 */
    int32_t lim224;                 /* 0x224 */
    uint8_t pad228[4];              /* 0x228 */
    uint32_t stream22c;             /* 0x22c */
    uint8_t pad230[0x4a0 - 0x230];  /* 0x230 */
    uint8_t flag4a0;                /* 0x4a0 */
};
_Static_assert(offsetof(Sub_548950, cur) == 0x004, "cur");
_Static_assert(offsetof(Sub_548950, flag20c) == 0x20c, "flag20c");
_Static_assert(offsetof(Sub_548950, count214) == 0x214, "count214");
_Static_assert(offsetof(Sub_548950, lim218) == 0x218, "lim218");
_Static_assert(offsetof(Sub_548950, lim21c) == 0x21c, "lim21c");
_Static_assert(offsetof(Sub_548950, lim220) == 0x220, "lim220");
_Static_assert(offsetof(Sub_548950, lim224) == 0x224, "lim224");
_Static_assert(offsetof(Sub_548950, stream22c) == 0x22c, "stream22c");
_Static_assert(offsetof(Sub_548950, flag4a0) == 0x4a0, "flag4a0");

GAME_FN(0x548950, THISCALL, uint32_t, Sub548950_Read_548950, (Sub_548950 *self)) {
    uint8_t *buf = (uint8_t *)guest_frame() + 0x8;

    if (self->flag20c == 0) {
        CALL_THIS(0x5486b0, self);
        if (self->flag20c == 0) {
            return 1;
        }
    }

    self->cur = 1 - self->cur;

    if (self->flag4a0 == 0) {
        {
            volatile uint32_t *p = (volatile uint32_t *)((uint8_t *)self + (((uint32_t)self->cur) << 8) + 8);
            int i;
            for (i = 0; i < 0x40; i++) {
                p[i] = 0;
            }
        }
        self->flag4a0 = 0;
        return 1;
    }

    for (;;) {
        uint32_t obj = self->stream22c;
        uint32_t *vt = *(uint32_t **)(uintptr_t)obj;
        CALL_STD(vt[0x19], obj);

        obj = self->stream22c;
        vt = *(uint32_t **)(uintptr_t)obj;
        uint32_t hr = CALL_STD(vt[9], obj, 0x50u, (uint32_t)(uintptr_t)buf);

        if (hr == 0x8007001eu) {
            obj = self->stream22c;
            vt = *(uint32_t **)(uintptr_t)obj;
            uint32_t more = CALL_STD(vt[7], obj);
            if (more != 0) {
                self->flag4a0 = 0;
                {
                    volatile uint32_t *p = (volatile uint32_t *)((uint8_t *)self + (((uint32_t)self->cur) << 8) + 8);
                    int i;
                    for (i = 0; i < 0x40; i++) {
                        p[i] = 0;
                    }
                }
                return 1;
            }
            if (self->flag4a0 != 0) {
                continue;
            }
            break;
        }
        if (hr != 0) {
            {
                volatile uint32_t *p = (volatile uint32_t *)((uint8_t *)self + (((uint32_t)self->cur) << 8) + 8);
                int i;
                for (i = 0; i < 0x40; i++) {
                    p[i] = 0;
                }
            }
            self->flag4a0 = 0;
            return 1;
        }
        break;
    }

    {
        int32_t v;
        uint8_t *slot;

        v = FIELD(int32_t, buf, 4);
        slot = (uint8_t *)self + (((uint32_t)self->cur) << 8);
        slot[8] = (uint8_t)(v < self->lim220);

        v = FIELD(int32_t, buf, 4);
        slot = (uint8_t *)self + (((uint32_t)self->cur) << 8);
        slot[9] = (uint8_t)(v > self->lim224);

        v = FIELD(int32_t, buf, 0);
        slot = (uint8_t *)self + (((uint32_t)self->cur) << 8);
        slot[10] = (uint8_t)(v < self->lim218);

        v = FIELD(int32_t, buf, 0);
        slot = (uint8_t *)self + (((uint32_t)self->cur) << 8);
        slot[11] = (uint8_t)(v > self->lim21c);

        if (self->count214 > 0) {
            int32_t i = 0;
            do {
                uint8_t b = buf[0x30 + i] & 0x80;
                uint8_t *s = (uint8_t *)self + (((uint32_t)self->cur) << 8);
                s[0xc + i] = b;
                i++;
            } while (i < self->count214);
        }
    }

    return 0;
}
