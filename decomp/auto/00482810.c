#include "../types/std.h"

/* reads a registry string value into a fresh buffer and copies it into a string object */
GAME_FN(0x482810, THISCALL, uint32_t, Registry_QueryString,
        (uint32_t self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4,
         uint32_t arg5, const char *valueName, uint32_t arg7, uint32_t arg8,
         String *outStr, uint32_t cbData))
{
    uint32_t type = 3;
    uint32_t keyPath[4];
    uint32_t keyCopy[4];
    uint32_t result;

    keyPath[0] = arg1;
    keyPath[1] = arg2;
    keyPath[2] = arg3;
    keyPath[3] = arg4;

    uint8_t *data = (uint8_t *)CALL(Mem_Alloc, cbData);
    *data = 0;

    CALL(String_CopyConstruct, keyCopy, keyPath);
    uint32_t hkey;
    CALL(Registry_OpenKey, self, keyCopy[0], keyCopy[1], keyCopy[2], keyCopy[3], &hkey);

    const char *name = valueName ? valueName : (const char *)ADDR(String_Empty);
    result = WIN32(RegQueryValueExA, hkey, name, 0, &type, data, &cbData);

    if (result == 0) {
        uint32_t len = 0;
        while (data[len] != 0) len++;
        if ((uint8_t)CALL(String_Reserve, outStr, len, 1) != 0) {
            uint8_t *dst = (uint8_t *)outStr->text;
            for (uint32_t i = 0; i < len; i++) dst[i] = data[i];
            outStr->length = len;
            outStr->text[len] = 0;
        }
    }

    if (data != 0) CALL(Mem_Free, data);

    String_Free((String *)keyPath);
    Text_Release((void *)valueName);

    return result;
}
