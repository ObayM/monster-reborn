#include "../types/registry.h"

/* decrements the reference count stored just before a refcounted buffer, freeing it at zero */
static void Ref_DecRef(uint32_t text)
{
    volatile uint8_t *users;
    uint8_t count;

    if (text == 0) return;
    users = (volatile uint8_t *)(text - 1);
    count = *users;
    if (count == 0 || count == 0xff) {
        CALL(Mem_Free, (uint32_t)users);
    } else {
        *users = (uint8_t)(count - 1);
    }
}

/* reads a DWORD registry value, taking the key and value names as by-value strings */
GAME_FN(0x482a70, THISCALL, int32_t, Registry_QueryDword,
        (Registry *self, uint32_t key_alloc, uint32_t key_text, uint32_t key_length, uint32_t key_room,
         uint32_t value_alloc, uint32_t value_text, uint32_t value_length, uint32_t value_room,
         uint32_t out_value))
{
    uint32_t *key_name = STACK_ARGS(uint32_t, 0);
    uint32_t key_copy[4];
    uint32_t size = 4;
    uint32_t type = 4;
    uint32_t hkey = (uint32_t)(uintptr_t)key_copy;

    CALL(String_CopyConstruct, key_copy, key_name);

    CALL(Registry_OpenKey, self, key_copy[0], key_copy[1], key_copy[2], key_copy[3], &hkey);

    uint32_t name = value_text;

    int32_t status = (int32_t)WIN32(RegQueryValueExA,
                                    hkey, name ? name : ADDR(String_Empty), 0,
                                    &type, out_value, &size);

    Ref_DecRef(key_text);

    key_name[1] = key_name[2] = key_name[3] = 0;

    Ref_DecRef(name);

    return status;
}
