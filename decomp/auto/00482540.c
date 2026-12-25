#include "../types/registry.h"

/* lets go of a string's text */
static void ReleaseStringRef(uint32_t text) {
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }
}

/* opens the key named by the first string, writes the third string into the value named by the second, then lets go of all three strings */
GAME_FN(0x482540, THISCALL, uint32_t, Registry_SetString, (
    Registry *self,
    uint32_t pathAlloc, uint32_t pathText, uint32_t pathLength, uint32_t pathRoom,
    uint32_t nameAlloc, uint32_t nameText, uint32_t nameLength, uint32_t nameRoom,
    uint32_t dataAlloc, uint32_t dataText, uint32_t dataLength, uint32_t dataRoom)) {

    String *path = STACK_ARGS(String, 0);
    uint32_t copy[4];
    uint32_t hkey = (uint32_t)(uintptr_t)copy;

    CALL(String_CopyConstruct, copy, path);
    CALL(Registry_OpenKey, self, copy[0], copy[1], copy[2], copy[3], &hkey);

    uint32_t name = nameText;
    uint32_t data = dataText;

    uint32_t status = WIN32(RegSetValueExA,
        hkey, name ? name : ADDR(String_Empty), 0, 1,
        data ? data : ADDR(String_Empty), dataLength);

    ReleaseStringRef(pathText);

    path->text = NULL;
    path->length = 0;
    path->room = 0;

    ReleaseStringRef(name);
    ReleaseStringRef(data);

    return status;
}
