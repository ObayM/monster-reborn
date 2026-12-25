#include "../decomp.h"

/* updates the string at this+0x1c from the global string and notifies the object at this+0x08 */
static uint32_t sub_494ad0_notify(uint32_t *self)
{
    uint32_t obj = *(uint32_t *)((uint8_t *)self + 8);
    uint32_t vt = *(uint32_t *)obj;
    return CALL_THIS(((uint32_t *)vt)[12], (uint32_t *)obj);
}

GAME_FN(0x494ad0, THISCALL, uint32_t, MusicPlayer_Close, (uint32_t *self))
{
    uint32_t len;
    uint32_t *str;
    uint32_t data;
    uint32_t cap;
    uint32_t i, j, n;
    uint8_t pref;
    const uint8_t *src;
    uint8_t *dst;

    CALL_THIS(((uint32_t *)self[0])[5], self);

    src = (const uint8_t *)ADDR(String_Blank);
    len = 0;
    while (src[len] != 0) {
        len++;
    }

    if (len > 0xfffffffdU) {
        CALL(String_ThrowLengthError);
    }

    str = (uint32_t *)((uint8_t *)self + 0x1c);
    data = str[1];

    if (data != 0) {
        pref = *(uint8_t *)(data - 1);
        if (pref != 0 && pref != 0xff) {
            if (len == 0) {
                *(uint8_t *)(data - 1) = (uint8_t)(pref - 1);
                CALL(String_Tidy, str, 0);
                return sub_494ad0_notify(self);
            }
            CALL(String_Grow, str, len);
            goto do_copy;
        }
    }

    if (len == 0) {
        CALL(String_Tidy, str, 1);
        return sub_494ad0_notify(self);
    }

    cap = str[3];
    if (cap > 0x1fU || cap < len) {
        CALL(String_Tidy, str, 1);
        CALL(String_Grow, str, len);
    }

do_copy:
    dst = (uint8_t *)str[1];
    n = len >> 2;
    for (i = 0; i < n; i++) {
        *(uint32_t *)(dst + (i << 2)) = *(const uint32_t *)(src + (i << 2));
    }
    j = len & 3U;
    for (i = 0; i < j; i++) {
        dst[(n << 2) + i] = src[(n << 2) + i];
    }

    data = str[1];
    str[2] = len;
    *(uint8_t *)(data + len) = 0;
    return sub_494ad0_notify(self);
}
