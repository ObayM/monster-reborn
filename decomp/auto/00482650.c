#include "../decomp.h"

static void ReleaseText(uint32_t text)
{
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t count = *users;

        if (count == 0 || count == 0xff) {
            (void)CALL(Mem_Free, text - 1);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }
}

/* writes a binary registry value under a key opened or created from a by-value key name string */
GAME_FN(0x482650, THISCALL, uint32_t, Registry_SetBinary,
        (uint32_t self, uint32_t key_alloc, uint32_t key_text, uint32_t key_length, uint32_t key_room,
         uint32_t name_alloc, uint32_t name_text, uint32_t name_length, uint32_t name_room,
         uint32_t data, uint32_t size))
{
    uint32_t *key = STACK_ARGS(uint32_t, 0);
    uint32_t key_copy[4];
    uint32_t hkey;
    uint32_t value_name;
    uint32_t status;

    hkey = (uint32_t)(uintptr_t)key_copy;
    (void)CALL(String_CopyConstruct, key_copy, key);
    (void)CALL(Registry_OpenKey, self, key_copy[0], key_copy[1], key_copy[2], key_copy[3], &hkey);

    uint32_t value_name_text = name_text;
    value_name = (value_name_text != 0) ? value_name_text : ADDR(String_Empty);

    status = WIN32(RegSetValueExA, hkey, value_name, 0, 3, data, size);

    ReleaseText(key_text);
    key[1] = key[2] = key[3] = 0;

    ReleaseText(value_name_text);

    return status;
}
