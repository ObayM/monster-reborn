#include "../types/registry.h"

/* opens the key named by the first string, reads the value named by the second, and releases both strings */
GAME_FN(0x482980, THISCALL, uint32_t, Registry_QueryBinary,
        (Registry *self, uint32_t pathAlloc, uint32_t pathText, uint32_t pathLength, uint32_t pathRoom,
         uint32_t nameAlloc, uint32_t nameText, uint32_t nameLength, uint32_t nameRoom,
         uint32_t data, uint32_t size))
{
    uint32_t copy[4];
    uint32_t hkey;
    uint32_t type = 3; /* REG_BINARY */
    uint32_t name = nameText ? nameText : ADDR(String_Empty);

    CALL(String_CopyConstruct, copy, STACK_ARGS(String, 0));
    CALL(Registry_OpenKey, self, copy[0], copy[1], copy[2], copy[3], &hkey);
    uint32_t status = WIN32(RegQueryValueExA, hkey, name, 0, &type, data, &size);

    Text_Release((void *)(uintptr_t)pathText);
    Text_Release((void *)(uintptr_t)nameText);
    return status;
}
