#include "../decomp.h"

/* selects the track sample closest to a reference value */
GAME_FN(0x5bf330, THISCALL, int32_t, sub_5bf330,
        (void *self, int32_t arg1, int32_t arg2, int32_t arg3, int32_t arg4, int32_t arg5))
{
    uint32_t buf[2];
    uint32_t base;
    uint32_t local10 = 0;
    int32_t count;
    int32_t result = 0;
    int32_t best = 9999;
    int32_t i;

    if (arg2 == arg5 && arg1 == arg4)
        return arg3;

    base = CALL(sub_45c140, arg1, arg2, arg3);

    if (arg2 == 0xb) {
        uint32_t p = CALL_THIS(AT_sub_5bf1c0, self, buf, arg1);
        base += *(uint32_t *)p;
        (void)*(uint32_t *)(p + 4);
    }

    switch (arg5) {
    case 0: case 1: case 2: case 3: case 4:
    case 5: case 6: case 7: case 8: case 9:
        count = 5;
        break;
    case 10: case 12: case 13: case 14: case 15:
        count = 1;
        break;
    case 11: {
        uint32_t track = (uint32_t)arg4 * 0x460u + GAME_VAR(uint32_t, 0x5f300c);
        uint32_t begin = FIELD(uint32_t, (void *)track, 4);

        if (begin == 0) {
            count = 0;
        } else {
            uint32_t end = FIELD(uint32_t, (void *)track, 8);
            uint32_t diff = end - begin;
            count = (int32_t)((diff >> 4) |
                              ((diff & 0x80000000u) ? 0xf0000000u : 0u));
        }

        {
            uint32_t p = CALL_THIS(AT_sub_5bf1c0, self, buf, arg4);
            local10 = *(uint32_t *)p;
            (void)*(uint32_t *)(p + 4);
        }
        break;
    }
    default:
        count = arg4;
        break;
    }

    for (i = 0; i < count; ++i) {
        uint32_t v = CALL(sub_45c140, arg4, arg5, i);
        uint32_t d = v - base + local10;
        uint32_t mask = (d & 0x80000000u) ? 0xffffffffu : 0u;
        uint32_t a = (d ^ mask) - mask;

        if ((int32_t)a < best) {
            result = i;
            best = (int32_t)a;
        }
    }

    return result;
}
