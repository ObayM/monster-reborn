#include "../decomp.h"

/* Loads a list file from under Mege/y/. */
GAME_FN(0x413db0, THISCALL, uint32_t, ImageList_LoadGameFile, (uint32_t *self, uint32_t arg)) {
    /* three std::string objects, kept as the raw dwords the string helpers pass around */
    uint32_t name[4] = {0, 0, 0, 0};
    uint32_t prefix[4] = {0, 0, 0, 0};
    uint32_t path[4] = {0, 0, 0, 0};
    uint8_t empty_alloc = 0;
    uint32_t name_text, prefix_text, result;
    uint8_t *text;
    uint8_t users;

    name_text = CALL(String_Construct, name, arg, (uint32_t)&arg);
    prefix_text = CALL(String_Construct, prefix, STR(0x5eb5e0, "Mege/y/"), (uint32_t)&empty_alloc);
    CALL(String_Concat, (uint32_t)path, prefix_text, name_text);
    result = CALL_THIS(*(uint32_t *)(*self), self, path[0], path[1], path[2], path[3]);

    text = (uint8_t *)prefix[1];
    if (text != 0) {
        users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, (uint32_t)(text - 1));
        } else {
            text[-1] = (uint8_t)(users - 1);
        }
    }

    text = (uint8_t *)name[1];
    prefix[1] = 0;
    prefix[2] = 0;
    prefix[3] = 0;
    if (text != 0) {
        users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, (uint32_t)(text - 1));
        } else {
            text[-1] = (uint8_t)(users - 1);
        }
    }
    return result;
}
