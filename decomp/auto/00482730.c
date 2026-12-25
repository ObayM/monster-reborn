#include "../types/registry.h"

/* lets go of one refcounted text handle: the last user frees the memory */
static void ReleaseTextHandle(uint32_t text)
{
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, (uint32_t)(text - 1));
        } else {
            *users = (uint8_t)(count - 1);
        }
    }
}

/* opens or creates the registry key named by the string in the stack arguments and writes one DWORD value under it */
GAME_FN(0x482730, THISCALL, int32_t, Registry_SetDword,
        (Registry *self, uint32_t key_alloc, char *key_text, uint32_t key_length, uint32_t key_room,
         uint32_t name_alloc, char *name_text, uint32_t name_length, uint32_t name_room, void *data))
{
    uint32_t *key = STACK_ARGS(uint32_t, 0);
    uint32_t key_copy[4];
    uint32_t hkey = (uint32_t)(uintptr_t)key_copy;

    CALL(String_CopyConstruct, key_copy, key);
    CALL(Registry_OpenKey, self, key_copy[0], key_copy[1], key_copy[2], key_copy[3], &hkey);

    int32_t status = (int32_t)WIN32(RegSetValueExA, hkey,
                                    name_text ? name_text : (char *)ADDR(String_Empty), 0, 4, data, 4);

    ReleaseTextHandle((uint32_t)key_text);
    key[1] = key[2] = key[3] = 0;
    ReleaseTextHandle((uint32_t)name_text);

    return status;
}
