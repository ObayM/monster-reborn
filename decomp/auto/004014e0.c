#include "../decomp.h"

static int GuidMatch16_4014e0(const uint32_t *a, uint32_t baddr) {
    const uint32_t *b = (const uint32_t *)baddr;
    return a[0] == b[0] && a[1] == b[1] && a[2] == b[2] && a[3] == b[3];
}

/* initializes game/com objects, configures media info and invokes the outer object */
GAME_FN(0x4014e0, THISCALL, int32_t, sub_4014e0, (uint8_t *self, uint32_t arg))
{
    uint32_t objFirst = 0;
    uint32_t objSecond = 0;
    int32_t hr;
    uint32_t *guid = (uint32_t *)(self + 0x290);

    *(uint32_t *)(self + 0x270) = 1;

    hr = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da338),
                           0x5ddb20, 0, 7, 0x5ddb10, &objFirst);
    if (hr < 0) goto cleanup;

    hr = (int32_t)CALL_STD(*(uint32_t *)(*(uint32_t *)objFirst + 0x34),
                           objFirst, guid);
    if (hr < 0) goto cleanup;

    hr = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da338),
                           0x5ddb20, 0, 7, 0x5ddb10, &objSecond);
    if (hr < 0) goto cleanup;

    hr = (int32_t)CALL_STD(*(uint32_t *)(*(uint32_t *)objSecond + 0x34),
                           objSecond, guid);
    if (hr < 0) goto cleanup;

    if (!GuidMatch16_4014e0(guid, 0x5ddae0) &&
        !GuidMatch16_4014e0(guid, 0x5ddad0) &&
        !GuidMatch16_4014e0(guid, 0x5ddab0)) {
        if (CALL(StrCmpLocale_5c362b, self + 0x14c, 0x5f23d4) != 0) {
            uint16_t buf[0x104];
            uint32_t len;
            CALL(sub_401d10, buf, self + 0x14c, 0x104);
            len = CALL(StrLenW_5c360e, buf);
            hr = (int32_t)CALL_STD(*(uint32_t *)(*(uint32_t *)objSecond + 0x48),
                                   objSecond, 0x5eb430, buf, len * 2 + 2, 1);
            if (hr < 0) goto cleanup;
        }
        if (*(uint32_t *)(self + 0x44) != 0) {
            hr = (int32_t)CALL_STD(*(uint32_t *)(*(uint32_t *)objSecond + 0x48),
                                   objSecond, 0x5eb424, self + 0x44, 4, 2);
            if (hr < 0) goto cleanup;
        }
    }

    {
        uint32_t info[18] = {0};
        uint32_t flag = 0;
        uint32_t outer;
        uint32_t fn;

        info[0] = 0x48;
        info[6] = *(uint32_t *)(self + 0x20);
        info[7] = *(uint32_t *)(self + 0x24);
        info[8] = *(uint32_t *)(self + 0x28);
        info[9] = *(uint32_t *)(self + 0x2c);

        if (GuidMatch16_4014e0(guid, 0x5ddae0) ||
            GuidMatch16_4014e0(guid, 0x5ddad0) ||
            GuidMatch16_4014e0(guid, 0x5ddab0)) {
            flag = 1;
        }

        outer = *(uint32_t *)(self + 4);
        fn = *(uint32_t *)(*(uint32_t *)outer + 0x64);
        hr = (int32_t)CALL_STD(fn, outer, info, objSecond, objFirst,
                                0, 0, 0xffffffffu, 0, 0xffffffffu, 0,
                                self + 0x274, flag);
    }

cleanup:
    if (objSecond != 0) {
        CALL_STD(*(uint32_t *)(*(uint32_t *)objSecond + 0x8), objSecond);
        objSecond = 0;
    }
    if (objFirst != 0) {
        CALL_STD(*(uint32_t *)(*(uint32_t *)objFirst + 0x8), objFirst);
    }
    return hr;
}
