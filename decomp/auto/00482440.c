#include "../decomp.h"

typedef struct DStr {
    uint32_t alloc;
    uint32_t text;
    uint32_t length;
    uint32_t room;
} DStr;

static void DStr_Release(uint32_t text) {
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }
}

/* finds a key by name and creates it when it is not there yet */
GAME_FN(0x482440, THISCALL, uint32_t, Registry_OpenKey, (uint32_t self, uint32_t key_alloc, uint32_t key_text, uint32_t key_length, uint32_t key_room, int32_t *out)) {
    DStr key_arg, name, copy, added;
    uint32_t hkey, created;

    key_arg.alloc = key_alloc;
    key_arg.text = key_text;
    key_arg.length = key_length;
    key_arg.room = key_room;

    name.alloc = key_alloc & 0xff;
    name.text = 0;
    name.length = 0;
    name.room = 0;
    CALL(String_AssignSub, &name, (uint32_t)&key_arg, 0, String_NoPosition);
    hkey = CALL(Registry_FindKey, self, name.alloc, name.text, name.length, name.room);
    *out = (int32_t)hkey;
    if (hkey == 0) {
        CALL(String_CopyConstruct, &copy, (uint32_t)&key_arg);
        created = CALL(Registry_CreateKey, self, copy.alloc, copy.text, copy.length, copy.room, (uint32_t)out);
        if (created != 0) {
            DStr_Release(key_arg.text);
            return created;
        }
        {
            uint32_t new_key = (uint32_t)*out;
            CALL(String_CopyConstruct, &added, (uint32_t)&key_arg);
            CALL(Registry_AddKey, self, added.alloc, added.text, added.length, added.room, new_key);
        }
    }
    DStr_Release(key_arg.text);
    return 0;
}
