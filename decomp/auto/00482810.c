#include "../decomp.h"

/* reads a registry string value into a freshly allocated buffer and copies it into a string object */
GAME_FN(0x482810, THISCALL, uint32_t, Registry_QueryString, (uint32_t self, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, const char *valueName, uint32_t p7, uint32_t p8, uint8_t *outStr, uint32_t cbData)) {
    uint32_t type = 3;
    uint32_t hkey;
    uint32_t src[4];
    uint32_t tmp[4];
    uint8_t *data;
    uint32_t result;
    const char *name;
    uint32_t len;
    uint32_t i;

    src[0] = p1; src[1] = p2; src[2] = p3; src[3] = p4;

    data = (uint8_t *)CALL(Mem_Alloc, cbData);
    *data = 0;

    CALL(String_CopyConstruct, tmp, src);
    CALL(Registry_OpenKey, self, tmp[0], tmp[1], tmp[2], tmp[3], &hkey);

    name = valueName ? valueName : (const char *)ADDR(String_Empty);
    result = WIN32(RegQueryValueExA, hkey, name, 0, &type, data, &cbData);

    if (result == 0) {
        len = 0;
        while (data[len] != 0) len++;
        if ((uint8_t)CALL(String_Reserve, outStr, len, 1) != 0) {
            uint8_t *dst = FIELD(uint8_t *, outStr, 4);
            for (i = 0; i < len; i++) dst[i] = data[i];
            FIELD(uint32_t, outStr, 8) = len;
            FIELD(uint8_t *, outStr, 4)[len] = 0;
        }
    }

    if (data != 0) {
        CALL(Mem_Free, data);
    }

    {
        uint8_t *s = (uint8_t *)src[1];
        if (s != 0) {
            uint8_t c = s[-1];
            if (c == 0 || c == 0xff) {
                CALL(Mem_Free, s - 1);
            } else {
                s[-1] = (uint8_t)(c - 1);
            }
        }
    }
    src[1] = 0;
    src[2] = 0;
    src[3] = 0;

    if (valueName != 0) {
        uint8_t *s = (uint8_t *)valueName;
        uint8_t c = s[-1];
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, s - 1);
        } else {
            s[-1] = (uint8_t)(c - 1);
        }
    }

    return result;
}
